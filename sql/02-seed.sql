SET search_path = airport, public;
\getenv admin_password AIRPORT_ADMIN_PASSWORD
\getenv operator_password AIRPORT_OPERATOR_PASSWORD
\getenv user_password AIRPORT_USER_PASSWORD

INSERT INTO accounts (email, password_hash, full_name, role, email_confirmed) VALUES
    ('admin@example.com', crypt(:'admin_password', gen_salt('bf', 11)), 'Администратор', 'ADMIN', true),
    ('operator@example.com', crypt(:'operator_password', gen_salt('bf', 11)), 'Оператор', 'OPERATOR', true),
    ('user@example.com', crypt(:'user_password', gen_salt('bf', 11)), 'Пользователь', 'USER', true)
ON CONFLICT (email) DO NOTHING;

INSERT INTO airports (id, name, city, country) VALUES
    ('00000000-0000-4000-8000-000000000001', 'Национальный аэропорт Минск', 'Минск', 'Беларусь'),
    ('00000000-0000-4000-8000-000000000002', 'Аэропорт Шереметьево', 'Москва', 'Россия'),
    ('00000000-0000-4000-8000-000000000003', 'Аэропорт имени Фредерика Шопена', 'Варшава', 'Польша')
ON CONFLICT (id) DO NOTHING;

INSERT INTO flights (flight_number, departure_airport_id, arrival_airport_id, departure_at, arrival_at, status) VALUES
    ('B2-101', '00000000-0000-4000-8000-000000000001', '00000000-0000-4000-8000-000000000002', '2026-12-15 08:30+03', '2026-12-15 10:15+03', 'SCHEDULED'),
    ('B2-205', '00000000-0000-4000-8000-000000000002', '00000000-0000-4000-8000-000000000003', '2026-12-16 09:00+03', '2026-12-16 11:20+01', 'SCHEDULED'),
    ('B2-310', '00000000-0000-4000-8000-000000000003', '00000000-0000-4000-8000-000000000001', '2026-12-17 14:10+01', '2026-12-17 17:00+03', 'DELAYED')
ON CONFLICT (flight_number, departure_at) DO NOTHING;
