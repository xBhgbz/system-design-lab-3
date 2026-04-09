INSERT INTO users(login, password, first_name, last_name) VALUES
('user1', 'pass', 'Ivan', 'Ivanov'),
('user2', 'pass', 'Petr', 'Petrov'),
('user3', 'pass', 'Anna', 'Sidorova'),
('user4', 'pass', 'Olga', 'Smirnova'),
('user5', 'pass', 'Sergey', 'Volkov'),
('user6', 'pass', 'Alex', 'Kuznetsov'),
('user7', 'pass', 'Maria', 'Popova'),
('user8', 'pass', 'Dmitry', 'Sokolov'),
('user9', 'pass', 'Elena', 'Lebedeva'),
('user10', 'pass', 'Max', 'Morozov');

INSERT INTO hotels(name, city, stars) VALUES
('Hilton', 'Moscow', 5),
('Marriott', 'Moscow', 5),
('Ibis', 'Moscow', 3),
('Radisson', 'SPB', 5),
('Nevsky Hotel', 'SPB', 4),
('Budget Inn', 'Kazan', 2),
('Grand Hotel', 'Kazan', 5),
('City Stay', 'Sochi', 3),
('Sea View', 'Sochi', 4),
('Comfort Hotel', 'Sochi', 3);

INSERT INTO bookings(user_id, hotel_id, start_date, end_date, cancelled) VALUES
(1, 1, '2026-05-01', '2026-05-05', false),
(2, 2, '2026-05-02', '2026-05-06', false),
(3, 3, '2026-05-03', '2026-05-07', false),
(4, 4, '2026-05-04', '2026-05-08', false),
(5, 5, '2026-05-05', '2026-05-09', false),
(6, 6, '2026-05-06', '2026-05-10', false),
(7, 7, '2026-05-07', '2026-05-11', false),
(8, 8, '2026-05-08', '2026-05-12', false),
(9, 9, '2026-05-09', '2026-05-13', false),
(10, 10, '2026-05-10', '2026-05-14', false);