#include <iostream>
#include <vector>
#include <limits>
#include <algorithm>
#include "httplib.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

void quickSort(std::vector<int>& arr, int low, int high) {
    int i = low;
    int j = high;
    int pivot = arr[low + (high - low) / 2];

    while (i <= j) {
        while (arr[i] < pivot)
            i++;

        while (arr[j] > pivot)
            j--;

        if (i <= j) {
            std::swap(arr[i], arr[j]);
            i++;
            j--;
        }
    }

    if (low < j)
        quickSort(arr, low, j);

    if (i < high)
        quickSort(arr, i, high);
}

int main() {
    httplib::Server server;

    server.Post("/api/v1/vector/sort",
        [](const httplib::Request& req, httplib::Response& res) {

        json data = json::parse(req.body, nullptr, false);

        if (data.is_discarded() || !data.is_object() ||
            !data.contains("numbers") ||
            !data["numbers"].is_array() ||
            data["numbers"].empty()) {

            res.status = 400;
            res.set_content(
                R"({"error":"Expected a non-empty array of integers"})",
                "application/json"
            );
            return;
        }

        std::vector<int> numbers;

        for (const auto& value : data["numbers"]) {

            if (!value.is_number_integer() &&
                !value.is_number_unsigned()) {

                res.status = 400;
                res.set_content(
                    R"({"error":"All elements must be integers"})",
                    "application/json"
                );
                return;
            }

            if (value.is_number_unsigned()) {
                auto number = value.get<json::number_unsigned_t>();

                if (number > static_cast<json::number_unsigned_t>(
                    std::numeric_limits<int>::max())) {

                    res.status = 400;
                    res.set_content(
                        R"({"error":"Integer is out of range"})",
                        "application/json"
                    );
                    return;
                }

                numbers.push_back(static_cast<int>(number));
            }
            else {
                auto number = value.get<json::number_integer_t>();

                if (number < std::numeric_limits<int>::min() ||
                    number > std::numeric_limits<int>::max()) {

                    res.status = 400;
                    res.set_content(
                        R"({"error":"Integer is out of range"})",
                        "application/json"
                    );
                    return;
                }

                numbers.push_back(static_cast<int>(number));
            }
        }

        std::vector<int> original = numbers;

        if (numbers.size() > 1) {
            quickSort(numbers, 0,
                static_cast<int>(numbers.size()) - 1);
        }

        json response;
        response["original"] = original;
        response["sorted"] = numbers;

        res.set_content(response.dump(4), "application/json");
    });

    server.Get("/openapi.json",
        [](const httplib::Request&, httplib::Response& res) {

        const std::string spec = R"JSON(
{
    "openapi": "3.0.0",
    "info": {
        "title": "Airport Server API",
        "version": "1.0.0",
        "description": "API для сортировки одномерного массива целых чисел по возрастанию методом Quick Sort. Вариант 7."
    },
    "servers": [
        {
            "url": "http://localhost:8080"
        }
    ],
    "paths": {
        "/api/v1/vector/sort": {
            "post": {
                "summary": "Сортировка массива целых чисел",
                "description": "Принимает массив целых чисел и сортирует его по возрастанию.",
                "requestBody": {
                    "required": true,
                    "content": {
                        "application/json": {
                            "schema": {
                                "type": "object",
                                "required": ["numbers"],
                                "properties": {
                                    "numbers": {
                                        "type": "array",
                                        "items": {
                                            "type": "integer",
                                            "format": "int32"
                                        },
                                        "example": [8, 3, 10, 1, 5]
                                    }
                                }
                            }
                        }
                    }
                },
                "responses": {
                    "200": {
                        "description": "Массив успешно отсортирован",
                        "content": {
                            "application/json": {
                                "example": {
                                    "original": [8, 3, 10, 1, 5],
                                    "sorted": [1, 3, 5, 8, 10]
                                }
                            }
                        }
                    },
                    "400": {
                        "description": "Некорректные входные данные",
                        "content": {
                            "application/json": {
                                "example": {
                                    "error": "All elements must be integers"
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
)JSON";

        res.set_content(spec, "application/json");
    });

    server.Get("/swagger",
        [](const httplib::Request&, httplib::Response& res) {

        const std::string html = R"HTML(
<!DOCTYPE html>
<html lang="ru">
<head>
    <meta charset="UTF-8">
    <title>Swagger UI - Airport Server API</title>

    <link rel="stylesheet"
          href="https://unpkg.com/swagger-ui-dist@5/swagger-ui.css">
</head>
<body>
    <div id="swagger-ui"></div>

    <script src="https://unpkg.com/swagger-ui-dist@5/swagger-ui-bundle.js"></script>

    <script>
        SwaggerUIBundle({
            url: "/openapi.json",
            dom_id: "#swagger-ui"
        });
    </script>
</body>
</html>
)HTML";

        res.set_content(html, "text/html; charset=utf-8");
    });

    std::cout << "Airport Server is running at http://localhost:8080"
              << std::endl;

    std::cout << "Swagger UI: http://localhost:8080/swagger"
              << std::endl;

    server.listen("localhost", 8080);

    return 0;
}