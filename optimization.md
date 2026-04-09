# Оптимизация запросов

## Индексы

Созданы индексы:

```sql
CREATE INDEX idx_users_login ON users(login);
CREATE INDEX idx_hotels_city ON hotels(city);
CREATE INDEX idx_bookings_user ON bookings(user_id);
```

Запрос с LIKE '%mask%' не может быть оптимизирован стандартными B-Tree индексами PostgreSQL. Для эффективной оптимизации требуется использование триграмного индекса. Я поискал, что такой можно установить расширением pg_trgm.