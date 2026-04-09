# Оптимизация запросов

## Индексы

Созданы индексы:

```sql
CREATE INDEX idx_users_login ON users(login);
CREATE INDEX idx_hotels_city ON hotels(city);
CREATE INDEX idx_bookings_user ON bookings(user_id);
```

`idx_users_login` - нужен для оптимизации запроса поиска пользователя по логину (при проверке регистрации)

`idx_hotels_city` - нужен для оптимизации запроса поиска отелей по городу

`idx_bookings_user` - нужен для оптимизации поиска бронирований пользователя

Запрос с LIKE '%mask%' не может быть оптимизирован стандартными B-Tree индексами PostgreSQL. Для эффективной оптимизации требуется использование триграмного индекса. Я поискал, что такой можно установить расширением pg_trgm.