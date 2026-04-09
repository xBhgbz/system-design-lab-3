CREATE TABLE users (
    id SERIAL PRIMARY KEY,
    login TEXT UNIQUE NOT NULL,
    password TEXT NOT NULL,
    first_name TEXT,
    last_name TEXT
);

CREATE TABLE hotels (
    id SERIAL PRIMARY KEY,
    name TEXT,
    city TEXT,
    stars INT
);

CREATE TABLE bookings (
    id SERIAL PRIMARY KEY,
    user_id INT REFERENCES users(id),
    hotel_id INT REFERENCES hotels(id),
    start_date DATE,
    end_date DATE,
    cancelled BOOLEAN
);

CREATE TABLE sessions (
    token TEXT PRIMARY KEY,
    user_id INT REFERENCES users(id)
);

CREATE INDEX idx_users_login ON users(login);
CREATE INDEX idx_hotels_city ON hotels(city);
CREATE INDEX idx_bookings_user ON bookings(user_id);