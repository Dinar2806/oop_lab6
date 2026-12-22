#include "campus_commands.h"
#include "criterion.h"
#include <algorithm>
#include <stdexcept>
#include <utility>

CampusCommands::CampusCommands(Repository<Student>& students, Repository<Room>& rooms,
                               Repository<Dormitory>& dormitories)
    : students_(students), rooms_(rooms), dormitories_(dormitories) {}

std::size_t CampusCommands::occupiedPlaces(int room_id, int except_student_id) const
{
    auto students = students_.all();
    return std::count_if(students.begin(), students.end(), [=](const auto& student)
    {
        return student->roomId() == room_id && student->id() != except_student_id;
    });
}

void CampusCommands::validateStudent(const Student& student) const
{
    if (student.roomId() == 0) return;

    auto room = rooms_.find(student.roomId());
    if (!room) throw std::invalid_argument("Комната не найдена");

    if (occupiedPlaces(room->id(), student.id()) >= static_cast<std::size_t>(room->capacity()))
    {
        throw std::invalid_argument("В комнате нет свободных мест");
    }
}

void CampusCommands::validateRoom(const Room& room) const
{
    if (!dormitories_.find(room.dormitoryId()))
    {
        throw std::invalid_argument("Общежитие не найдено");
    }

    auto rooms = rooms_.all();
    bool duplicate = std::any_of(rooms.begin(), rooms.end(), [&](const auto& other)
    {
        return other->id() != room.id() && other->dormitoryId() == room.dormitoryId() &&
               other->number() == room.number();
    });
    if (duplicate) throw std::invalid_argument("Комната с таким номером уже есть в общежитии");

    if (occupiedPlaces(room.id()) > static_cast<std::size_t>(room.capacity()))
    {
        throw std::invalid_argument("Вместимость меньше числа заселённых студентов");
    }
}

bool CampusCommands::addStudent(Student student)
{
    if (students_.find(student.id())) return false;
    validateStudent(student);
    return students_.insert(std::make_shared<const Student>(std::move(student)));
}

bool CampusCommands::updateStudent(Student student)
{
    if (!students_.find(student.id())) return false;
    validateStudent(student);
    return students_.update(std::make_shared<const Student>(std::move(student)));
}

bool CampusCommands::removeStudent(int id)
{
    return students_.remove(id);
}

bool CampusCommands::addRoom(std::shared_ptr<const Room> room)
{
    if (!room) throw std::invalid_argument("Пустая запись");
    if (rooms_.find(room->id())) return false;
    validateRoom(*room);
    return rooms_.insert(std::move(room));
}

bool CampusCommands::updateRoom(std::shared_ptr<const Room> room)
{
    if (!room) throw std::invalid_argument("Пустая запись");
    if (!rooms_.find(room->id())) return false;
    validateRoom(*room);
    return rooms_.update(std::move(room));
}

bool CampusCommands::removeRoom(int id)
{
    if (!rooms_.find(id)) return false;
    if (occupiedPlaces(id) != 0)
    {
        throw std::invalid_argument("Сначала выселите студентов из комнаты");
    }
    return rooms_.remove(id);
}

std::size_t CampusCommands::removeRooms(const Criterion& criterion)
{
    auto rooms = rooms_.all();
    auto it = std::remove_if(rooms.begin(), rooms.end(),
    [&](const auto& room)
    {
        return !criterion.matches(*room);
    });

    rooms.erase(it, rooms.end());

    // Проверяем всю выборку до удаления первой записи.
    for (const auto& room : rooms)
    {
        if (occupiedPlaces(room->id()) != 0)
        {
            throw std::invalid_argument("В выборке есть заселённые комнаты");
        }
    }

    std::size_t removed = 0;
    for (const auto& room : rooms)
    {
        if (rooms_.remove(room->id())) removed++;
    }
    return removed;
}

bool CampusCommands::addDormitory(Dormitory dormitory)
{
    return dormitories_.insert(std::make_shared<const Dormitory>(std::move(dormitory)));
}

bool CampusCommands::updateDormitory(Dormitory dormitory)
{
    return dormitories_.update(std::make_shared<const Dormitory>(std::move(dormitory)));
}

bool CampusCommands::removeDormitory(int id)
{
    auto rooms = rooms_.all();
    if (std::any_of(rooms.begin(), rooms.end(), [=](const auto& room) { return room->dormitoryId() == id; }))
    {
        throw std::invalid_argument("Сначала удалите комнаты общежития");
    }
    return dormitories_.remove(id);
}
