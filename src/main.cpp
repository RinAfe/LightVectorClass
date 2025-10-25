#include "../include/myvectorhead.h"
#include <iostream>
#include <cassert>

//для тестов
void test_constructors();
void test_assignment_operators();
void test_access_methods();
void test_push_back();
void test_complex_scenario();
void test_different_types();

int main() {
    std::cout << "Запуск тестов Vector...\n" << std::endl;

    try {
        test_constructors();
        test_assignment_operators();
        test_access_methods();
        test_push_back();
        test_complex_scenario();
        test_different_types();

        std::cout << "\n🎉 ВСЕ ТЕСТЫ ПРОЙДЕНЫ! Реализация Vector корректна! 🎉" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "❌ ОШИБКА: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}

void test_constructors() {
    std::cout << "=== Тестирование конструкторов ===" << std::endl;

    Vector<int> v1;
    assert(v1.size() == 0);
    std::cout << "Конструктор по умолчанию: ОК" << std::endl;

    Vector<int> v2(3); // Уменьшил размер для теста
    assert(v2.size() == 3);
    std::cout << "Конструктор с размером: ОК" << std::endl;

    Vector<int> v3 = {1, 2, 3, 4, 5}; // Уменьшил размер
    assert(v3.size() == 5);
    assert(v3[0] == 1 && v3[4] == 5);
    std::cout << "Конструктор с initializer_list: ОК" << std::endl;

    Vector<int> v4 = v3;
    assert(v4.size() == 5);
    assert(v4[0] == 1 && v4[2] == 3);
    std::cout << "Конструктор копирования: ОК" << std::endl;

    Vector<int> v5 = std::move(v4);
    assert(v5.size() == 5);
    assert(v5[0] == 1 && v5[2] == 3);
    assert(v4.size() == 0);
    std::cout << "Конструктор перемещения: ОК" << std::endl;
}

void test_assignment_operators() {
    std::cout << "\n=== Тестирование операторов присваивания ===" << std::endl;

    Vector<int> v1 = {1, 2};
    Vector<int> v2 = {3, 4};

    v2 = v1;
    assert(v2.size() == 2);
    assert(v2[0] == 1 && v2[1] == 2);
    std::cout << "Оператор копирующего присваивания: ОК" << std::endl;

    Vector<int> v3 = {5, 6};
    v2 = std::move(v3);
    assert(v2.size() == 2);
    assert(v2[0] == 5 && v2[1] == 6);
    assert(v3.size() == 0);
    std::cout << "Оператор перемещающего присваивания: ОК" << std::endl;

    v1 = v1;
    assert(v1.size() == 2);
    assert(v1[0] == 1);
    std::cout << "Самоприсваивание: ОК" << std::endl;
}

void test_access_methods() {
    std::cout << "\n=== Тестирование методов доступа ===" << std::endl;

    // Начнём с простого теста
    std::cout << "Создание вектора..." << std::endl;
    Vector<int> v = {10, 20};

    std::cout << "Тест operator[]..." << std::endl;
    assert(v[0] == 10);
    assert(v[1] == 20);
    v[0] = 15;
    assert(v[0] == 15);
    std::cout << "Оператор []: ОК" << std::endl;

    std::cout << "Тест at()..." << std::endl;
    assert(v.at(1) == 20);
    v.at(1) = 25;
    assert(v.at(1) == 25);
    std::cout << "Метод at(): ОК" << std::endl;

    std::cout << "Тест исключения..." << std::endl;
    try {
        v.at(5);
        assert(false);
    } catch (const std::out_of_range&) {
        std::cout << "Исключение out_of_range: ОК" << std::endl;
    }
}

void test_push_back() {
    std::cout << "\n=== Тестирование push_back ===" << std::endl;

    Vector<int> v;
    assert(v.size() == 0);

    v.push_back(1);
    assert(v.size() == 1);
    assert(v[0] == 1);

    v.push_back(2);
    assert(v.size() == 2);
    assert(v[0] == 1 && v[1] == 2);

    std::cout << "Метод push_back: ОК" << std::endl;
}

void test_complex_scenario() {
    std::cout << "\n=== Тестирование сложного сценария ===" << std::endl;

    Vector<int> v1 = {1};
    Vector<int> v2 = v1;

    v1.push_back(2);
    v2.push_back(3);

    assert(v1.size() == 2);
    assert(v2.size() == 2);

    v1 = std::move(v2);
    assert(v1.size() == 2);
    assert(v2.size() == 0);

    std::cout << "Сложный сценарий: ОК" << std::endl;
}

void test_different_types() {
    std::cout << "\n=== Тестирование разных типов данных ===" << std::endl;

    Vector<int> int_vec = {1, 2};
    assert(int_vec.size() == 2);

    Vector<double> double_vec = {1.1};
    assert(double_vec.size() == 1);

    std::cout << "Разные типы данных: ОК" << std::endl;
}