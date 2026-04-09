#include "storage.h"
#include <Poco/UUIDGenerator.h>
#include <Poco/Data/PostgreSQL/Connector.h>
#include <Poco/Data/Session.h>
#include <Poco/Data/Statement.h>
#include <Poco/Crypto/DigestEngine.h>
#include <Poco/Base64Encoder.h>
#include <sstream>

using namespace Poco::Data;
using namespace Poco::Data::Keywords;

// Функция для хеширования пароля
static std::string hashPassword(const std::string& password) {
    Poco::Crypto::DigestEngine engine("SHA256");
    engine.update(password.data(), password.size());
    const auto& digest = engine.digest();
    
    std::ostringstream oss;
    Poco::Base64Encoder encoder(oss);
    encoder.write(reinterpret_cast<const char*>(&digest[0]), digest.size());
    encoder.close();
    
    return oss.str();
}

// Функция для проверки пароля
static bool verifyPassword(const std::string& password, const std::string& hash) {
    std::string computedHash = hashPassword(password);
    return computedHash == hash;
}

Storage& Storage::instance() {
    static Storage s;
    return s;
}

Storage::Storage() {
    Poco::Data::PostgreSQL::Connector::registerConnector();
    _session = std::make_unique<Session>(
        "PostgreSQL",
        "host=postgres port=5432 dbname=app user=postgres password=postgres"
    );
}

int Storage::createUser(const std::string& login, const std::string& pass, const std::string& fn, const std::string& ln) {
    std::string loginCopy = login;
    std::string hashedPassword = hashPassword(pass);
    std::string fnCopy = fn;
    std::string lnCopy = ln;

    int existingId = -1;
    Statement select(*_session);
    select << "SELECT id FROM users WHERE login = $1",
        into(existingId), use(loginCopy);
    select.execute();
        
    if (existingId != -1) return -1;

    Statement insert(*_session);
    insert << "INSERT INTO users (login, password, first_name, last_name) VALUES ($1, $2, $3, $4)",
        use(loginCopy), use(hashedPassword), use(fnCopy), use(lnCopy);
    insert.execute();

    // Получаем ID созданного пользователя
    int id = -1;
    Statement selectId(*_session);
    selectId << "SELECT id FROM users WHERE login = $1",
        into(id), use(loginCopy);
    selectId.execute();
    
    return id;
}

User* Storage::findUserByLogin(const std::string& login) {
    static User u;
    u.id = 0;
    
    std::string loginCopy = login;

    Statement select(*_session);
    select << "SELECT id, login, password, first_name, last_name FROM users WHERE login = $1",
        into(u.id), into(u.login), into(u.password),
        into(u.firstName), into(u.lastName),
        use(loginCopy);
    select.execute();

    if (u.id == 0) return nullptr;
    return &u;
}

// Новый метод для проверки учетных данных
User* Storage::authenticateUser(const std::string& login, const std::string& password) {
    User* user = findUserByLogin(login);
    if (!user) return nullptr;
    
    if (verifyPassword(password, user->password)) {
        return user;
    }
    
    return nullptr;
}

std::vector<User> Storage::findUsersByMask(const std::string& mask) {
    std::vector<User> res;
    std::string pattern = "%" + mask + "%";
    
    int id;
    std::string login, password, firstName, lastName;

    Statement select(*_session);
    select << "SELECT id, login, password, first_name, last_name "
              "FROM users WHERE first_name || ' ' || last_name LIKE $1",
        into(id), into(login), into(password), 
        into(firstName), into(lastName),
        use(pattern);

    while (!select.done()) {
        if (select.execute()) {
            User u;
            u.id = id;
            u.login = login;
            u.password = password;
            u.firstName = firstName;
            u.lastName = lastName;
            res.push_back(u);
        }
    }

    return res;
}

User* Storage::getUserById(int id) {
    static User u;
    u.id = 0;

    Statement select(*_session);
    select << "SELECT id, login, password, first_name, last_name FROM users WHERE id = $1",
        into(u.id), into(u.login), into(u.password),
        into(u.firstName), into(u.lastName),
        use(id);
    select.execute();

    if (u.id == 0) return nullptr;
    return &u;
}

int Storage::createHotel(const std::string& name, const std::string& city, int stars) {
    std::string nameCopy = name;
    std::string cityCopy = city;

    Statement insert(*_session);
    insert << "INSERT INTO hotels (name, city, stars) VALUES ($1, $2, $3)",
        use(nameCopy), use(cityCopy), use(stars);
    insert.execute();

    int id = -1;
    Statement selectId(*_session);
    selectId << "SELECT currval('hotels_id_seq')",
        into(id);
    selectId.execute();
    
    return id;
}

std::vector<Hotel> Storage::getAllHotels() {
    std::vector<Hotel> res;
    
    int id, stars;
    std::string name, city;

    Statement select(*_session);
    select << "SELECT id, name, city, stars FROM hotels",
        into(id), into(name), into(city), into(stars);

    while (!select.done()) {
        if (select.execute()) {
            Hotel h;
            h.id = id;
            h.name = name;
            h.city = city;
            h.stars = stars;
            res.push_back(h);
        }
    }

    return res;
}

std::vector<Hotel> Storage::findHotelsByCity(const std::string& city) {
    std::vector<Hotel> res;
    
    int id, stars;
    std::string name, cityName;
    std::string cityCopy = city;

    Statement select(*_session);
    select << "SELECT id, name, city, stars FROM hotels WHERE city = $1",
        into(id), into(name), into(cityName), into(stars), use(cityCopy);

    while (!select.done()) {
        if (select.execute()) {
            Hotel h;
            h.id = id;
            h.name = name;
            h.city = cityName;
            h.stars = stars;
            res.push_back(h);
        }
    }

    return res;
}

int Storage::createBooking(int userId, int hotelId, const std::string& start, const std::string& end) {
    std::string startCopy = start;
    std::string endCopy = end;

    Statement insert(*_session);
    insert << "INSERT INTO bookings (user_id, hotel_id, start_date, end_date, cancelled) "
                "VALUES ($1, $2, $3, $4, false)",
        use(userId), use(hotelId), use(startCopy), use(endCopy);
    insert.execute();

    int id = -1;
    Statement selectId(*_session);
    selectId << "SELECT currval('bookings_id_seq')",
        into(id);
    selectId.execute();
    
    return id;
}

std::vector<Booking> Storage::getUserBookings(int userId) {
    std::vector<Booking> res;
    
    int id, hotelId, userId_;
    std::string startDate, endDate;
    bool cancelled;
    
    Statement select(*_session);
    select << "SELECT id, user_id, hotel_id, start_date, end_date, cancelled "
              "FROM bookings WHERE user_id = $1",
        into(id), into(userId_), into(hotelId),
        into(startDate), into(endDate), into(cancelled),
        use(userId);
    
    while (!select.done()) {
        if (select.execute()) {
            Booking b;
            b.id = id;
            b.userId = userId_;
            b.hotelId = hotelId;
            b.startDate = startDate;
            b.endDate = endDate;
            b.cancelled = cancelled;
            res.push_back(b);
        }
    }
    
    return res;
}

bool Storage::cancelBooking(int bookingId) {
    Statement update(*_session);
    update << "UPDATE bookings SET cancelled = true WHERE id = $1",
        use(bookingId);
    std::size_t updated = update.execute();
    
    return updated > 0;
}

std::string Storage::createSession(int userId) {
    Poco::UUID uuid = Poco::UUIDGenerator::defaultGenerator().createRandom();
    std::string token = uuid.toString();
    std::string tokenCopy = token;

    Statement insert(*_session);
    insert << "INSERT INTO sessions (token, user_id) VALUES ($1, $2)",
        use(tokenCopy), use(userId);
    insert.execute();

    return token;
}

int Storage::validateSession(const std::string& token) {
    int userId = -1;
    std::string tokenCopy = token;

    Statement select(*_session);
    select << "SELECT user_id FROM sessions WHERE token = $1",
        into(userId), use(tokenCopy);
    select.execute();

    return userId;
}

void Storage::destroySession(const std::string& token) {
    std::string tokenCopy = token;
    
    Statement del(*_session);
    del << "DELETE FROM sessions WHERE token = $1",
        use(tokenCopy);
    del.execute();
}