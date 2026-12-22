#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include "campus_commands.h"
#include "map_repository.h"
#include "room_criterion.h"
#include "room_queries.h"

struct EndOfInput {};

std::string read_line(const char* prompt)
{
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) throw EndOfInput();
    return line;
}

int read_int(const char* prompt)
{
    std::istringstream input(read_line(prompt));
    int value;

    if (!(input >> value))
    {
        throw std::invalid_argument("Введите целое число");
    }

    input >> std::ws;
    if (!input.eof())
    {
        throw std::invalid_argument("Лишние символы");
    }

    return value;
}

template <typename Factory>
using Options = std::vector<std::pair<std::string, Factory>>;

using RoomFactory = std::function<std::shared_ptr<const Room>(int, int, int, int)>;
using CriterionFactory = std::function<std::unique_ptr<Criterion>()>;

template <typename Factory>
const Factory& choose(const Options<Factory>& options)
{
    for (std::size_t i = 0; i < options.size(); i++)
    {
        std::cout << i + 1 << ". " << options[i].first << '\n';
    }
    int choice = read_int("$ ");
    if (choice <= 0 || static_cast<std::size_t>(choice) > options.size())
    {
        throw std::invalid_argument("Неизвестный вариант");
    }
    return options[choice - 1].second;
}

template <typename T>
std::shared_ptr<const Room> create_room(int id, int dormitory_id, int number, int floor)
{
    return std::make_shared<const T>(id, dormitory_id, number, floor);
}

Student read_student(int id)
{
    auto name = read_line("ФИО студента: ");
    int room_id = read_int("ID комнаты (0, если не заселён): ");
    return Student(id, std::move(name), room_id);
}

Dormitory read_dormitory(int id)
{
    auto name = read_line("Название общежития: ");
    auto address = read_line("Адрес: ");
    return Dormitory(id, std::move(name), std::move(address));
}

std::shared_ptr<const Room> read_room(int id, const Options<RoomFactory>& types)
{
    int dormitory_id = read_int("ID общежития: ");
    int number = read_int("Номер комнаты: ");
    int floor = read_int("Этаж: ");

    std::cout << "Выберите тип комнаты.\n";
    return choose(types)(id, dormitory_id, number, floor);
}

template <typename T>
void print_records(const std::vector<std::shared_ptr<const T>>& records)
{
    std::cout << "Записей: " << records.size() << '\n';
    std::for_each(records.begin(), records.end(), [](const auto& record)
    {
        std::cout << *record << '\n';
    });
}

template <typename T, typename Read, typename Add, typename Update, typename Remove>
void table_menu(const char* title, const ReadRepository<T>& table, Read read_record,
                Add add, Update update, Remove remove)
{
    std::cout << "=============== " << title << " ===============\n"
              << "1. Добавить запись\n"
              << "2. Найти запись по ID\n"
              << "3. Изменить запись\n"
              << "4. Удалить запись\n"
              << "5. Напечатать таблицу\n"
              << "0. Назад\n"
              << "====================================\n";

    while (true)
    {
        try
        {
            switch (read_int("$ "))
            {
            case 1:
            {
                int id = read_int("ID: ");
                if (table.find(id))
                {
                    std::cout << "Запись уже существует.\n";
                    break;
                }
                if (add(read_record(id))) std::cout << "Запись добавлена.\n";
                break;
            }
            case 2:
            {
                auto record = table.find(read_int("ID: "));
                if (record) std::cout << *record << '\n';
                else std::cout << "Запись не найдена.\n";
                break;
            }
            case 3:
            {
                int id = read_int("ID: ");
                if (!table.find(id))
                {
                    std::cout << "Запись не найдена.\n";
                    break;
                }
                if (update(read_record(id))) std::cout << "Запись изменена.\n";
                break;
            }
            case 4:
                if (remove(read_int("ID: "))) std::cout << "Запись удалена.\n";
                else std::cout << "Запись не найдена.\n";
                break;

            case 5:
                print_records(table.all());
                break;

            case 0:
                return;

            default:
                std::cout << "Неизвестная операция.\n";
                break;
            }
        }
        catch (const std::invalid_argument& error)
        {
            std::cout << "Ошибка: " << error.what() << '\n';
        }
    }
}

void query_menu(CampusCommands& commands, const RoomQueries& queries,
                const Options<CriterionFactory>& criteria)
{
    std::cout << "=============== КОМНАТЫ ===============\n"
              << "1. Выбрать комнаты по критерию\n"
              << "2. Посчитать комнаты по критерию\n"
              << "3. Сумма месячной платы\n"
              << "4. Средняя месячная плата\n"
              << "5. Топ-N по месячной плате\n"
              << "6. Удалить комнаты по критерию\n"
              << "0. Назад\n"
              << "====================================\n";

    while (true)
    {
        try
        {
            int choice = read_int("$ ");
            if (choice == 0) return;
            if (choice < 1 || choice > 6)
            {
                std::cout << "Неизвестная операция.\n";
                continue;
            }

            std::cout << "Выберите критерий.\n";
            auto criterion = choose(criteria)();

            switch (choice)
            {
            case 1:
                print_records(queries.select(*criterion));
                break;

            case 2:
                std::cout << "Количество комнат: " << queries.count(*criterion) << '\n';
                break;

            case 3:
                std::cout << "Сумма: " << queries.totalPrice(*criterion) << " руб./мес.\n";
                break;

            case 4:
                std::cout << "Средняя плата: " << queries.averagePrice(*criterion) << " руб./мес.\n";
                break;

            case 5:
            {
                int n = read_int("N: ");
                if (n < 0) throw std::invalid_argument("N должно быть >= 0");
                print_records(queries.top(static_cast<std::size_t>(n), *criterion));
                break;
            }
            case 6:
            {
                auto removed = commands.removeRooms(*criterion);
                std::cout << "Удалено комнат: " << removed << '\n';
                break;
            }
            }
        }
        catch (const std::invalid_argument& error)
        {
            std::cout << "Ошибка: " << error.what() << '\n';
        }
    }
}

void print_menu()
{
    std::cout << "=============== MENU ===============\n"
              << "1. Студенты\n"
              << "2. Комнаты\n"
              << "3. Общежития\n"
              << "4. Поиск и статистика комнат\n"
              << "5. Показать меню\n"
              << "0. Выход\n"
              << "====================================\n";
}

void menu(CampusCommands& commands, const RoomQueries& queries,
          const ReadRepository<Student>& students, const ReadRepository<Room>& rooms,
          const ReadRepository<Dormitory>& dormitories, const Options<RoomFactory>& types,
          const Options<CriterionFactory>& criteria)
{
    print_menu();
    while (true)
    {
        try
        {
            switch (read_int("$ "))
            {
            case 1:
                table_menu("СТУДЕНТЫ", students, read_student,
                           [&](Student student) { return commands.addStudent(std::move(student)); },
                           [&](Student student) { return commands.updateStudent(std::move(student)); },
                           [&](int id) { return commands.removeStudent(id); });
                break;

            case 2:
                table_menu("КОМНАТЫ", rooms, [&](int id) { return read_room(id, types); },
                           [&](auto room) { return commands.addRoom(std::move(room)); },
                           [&](auto room) { return commands.updateRoom(std::move(room)); },
                           [&](int id) { return commands.removeRoom(id); });
                break;

            case 3:
                table_menu("ОБЩЕЖИТИЯ", dormitories, read_dormitory,
                           [&](Dormitory dormitory) { return commands.addDormitory(std::move(dormitory)); },
                           [&](Dormitory dormitory) { return commands.updateDormitory(std::move(dormitory)); },
                           [&](int id) { return commands.removeDormitory(id); });
                break;

            case 4:
                query_menu(commands, queries, criteria);
                break;

            case 5:
                print_menu();
                break;

            case 0:
                return;

            default:
                std::cout << "Неизвестная операция.\n";
                break;
            }
        }
        catch (const std::invalid_argument& error)
        {
            std::cout << "Ошибка: " << error.what() << '\n';
        }
    }
}

int main()
{
    MapRepository<Student> students;
    MapRepository<Room> rooms;
    MapRepository<Dormitory> dormitories;
    CampusCommands commands(students, rooms, dormitories);
    RoomQueries queries(rooms);

    const Options<RoomFactory> types = {
        {"Стандартная", create_room<StandardRoom>},
        {"Улучшенная", create_room<ImprovedRoom>},
        {"Люкс", create_room<LuxuryRoom>}
    };

    const Options<CriterionFactory> criteria = {
        {"По этажу", [] { return std::make_unique<FloorCriterion>(read_int("Этаж: ")); }},
        {"По общежитию", [] { return std::make_unique<DormitoryCriterion>(read_int("ID общежития: ")); }},
        {"Все комнаты", [] { return std::make_unique<AllRoomsCriterion>(); }}
    };

    try
    {
        menu(commands, queries, students, rooms, dormitories, types, criteria);
    }
    catch (const EndOfInput&)
    {
    }
    std::cout << "Завершение работы.\n";
    return 0;
}
