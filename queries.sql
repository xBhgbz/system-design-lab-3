-- Создание пользователя
INSERT INTO users(login, password, first_name, last_name)
VALUES ($1, $2, $3, $4);

-- Поиск по логину
SELECT * FROM users WHERE login = $1;

-- Поиск по маске
SELECT * FROM users
WHERE first_name || ' ' || last_name LIKE '%' || $1 || '%';

-- Создание отеля
INSERT INTO hotels(name, city, stars)
VALUES ($1, $2, $3);

-- Получение всех отелей
SELECT * FROM hotels;

-- Поиск по городу
SELECT * FROM hotels WHERE city = $1;

-- Создание бронирования
INSERT INTO bookings(user_id, hotel_id, start_date, end_date, cancelled)
VALUES ($1, $2, $3, $4, false);

-- Получение бронирований пользователя
SELECT * FROM bookings WHERE user_id = $1;

-- Отмена бронирования
UPDATE bookings SET cancelled = true WHERE id = $1;