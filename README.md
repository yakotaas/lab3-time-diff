# Информационная система «Аэропорт»

Сервер C++17 из лабораторной №3 с REST API информационной системы
и PostgreSQL из лабораторной №4. Сортировка доступна по прежнему
маршруту `POST /api/v1/vector/sort`.

## Лабораторная №4

`sql/00-create-database.sql` выполняется через psql в БД `postgres`.
Затем выполните `01-schema.sql` и `02-seed.sql` в БД `airport`.
Для наполнения передайте `AIRPORT_ADMIN_PASSWORD`,
`AIRPORT_OPERATOR_PASSWORD` и `AIRPORT_USER_PASSWORD` в окружении psql.
Инициализация контейнера сама создаёт БД через `POSTGRES_DB`.

Для сборки вне Docker установите CMake, компилятор C++17, заголовки libpq
и libcurl. Выполните `cmake -S . -B build` и `cmake --build build`.
Запустите сервер из каталога, где лежит `openapi.yaml`, предварительно
настроив `DATABASE_URL` и `SMTP_URL`. По умолчанию сервер слушает
`127.0.0.1:8080`. Swagger UI доступен по `/swagger`.
Команда `python tools/generate_openapi.py` обновляет спецификацию.

Вход возвращает `data.token`. Передавайте его в заголовке
`Authorization: Bearer <token>`. Выход и сброс пароля отзывают сессии.
Просмотр рейсов открыт. Операции с рейсами доступны оператору и
администратору. Справочник аэропортов и управление операторами доступны
администратору. Ограничение запросов действует на IP-адрес соединения
для всех маршрутов `/api/v1/`, по умолчанию 120 запросов в минутном окне.
Дата поиска рейса интерпретируется по часовому поясу Минска.

## Лабораторная №5

В PowerShell выполните:

```powershell
Copy-Item .env.example .env
docker compose up --build -d --wait
docker compose ps
python -X utf8 tools/check_deployment.py
```

Compose собирает API и производный образ PostgreSQL с SQL-скриптами
инициализации. Объём `airport-db` сохраняет данные между запусками.
API доступен на http://127.0.0.1:18084/api/v1/flights, Swagger UI — на
http://127.0.0.1:18084/swagger, Mailpit — на http://127.0.0.1:18085.
По умолчанию порты опубликованы только на локальном интерфейсе.

Для воспроизведения проверки ограничения запросов задайте
`$env:RATE_LIMIT = '4'`, пересоздайте API командой
`docker compose up -d --force-recreate api` и выполните
`python tools/check_deployment.py --rate`. Затем удалите переменную
из окружения и пересоздайте API с обычным лимитом.

Для публикации образа выполните вход в Docker Hub под учётной записью
с правом записи и замените `<namespace>` в командах:

```powershell
docker tag airport-labs-api:local <namespace>/airport-labs-api:1.0
docker push <namespace>/airport-labs-api:1.0
```

На внешнем хосте укажите опубликованный тег в `AIRPORT_IMAGE`,
замените демонстрационные пароли и разместите API за HTTPS-прокси.
PostgreSQL и Mailpit остаются в частной сети. После запуска проверьте
`/health`, `/api/v1/flights` и `/swagger` по домену площадки. Лимит
на стороне приложения считается по адресу непосредственного
клиента, поэтому за прокси запросы используют общий лимит.
