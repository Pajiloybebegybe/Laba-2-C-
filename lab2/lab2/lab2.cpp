#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <algorithm>
#include <iomanip>
#include <cstdlib>
#include <ctime>

class Musician {
private:
    std::string name;
    std::string surname;
    std::string gender;
    int birthYear;
    std::string instrument;
    int rating;

public:
    // Конструкторы
    Musician() : name(""), surname(""), gender(""), birthYear(0), instrument(""), rating(0) {}

    Musician(const std::string& n, const std::string& s, const std::string& g,
        int by, const std::string& instr, int r)
        : name(n), surname(s), gender(g), birthYear(by), instrument(instr), rating(r) {
    }

    // Сеттеры
    void setName(const std::string& n) { name = n; }
    void setSurname(const std::string& s) { surname = s; }
    void setGender(const std::string& g) { gender = g; }
    void setBirthYear(int by) { birthYear = by; }
    void setInstrument(const std::string& instr) { instrument = instr; }
    void setRating(int r) { rating = r; }

    // Геттеры
    std::string getName() const { return name; }
    std::string getSurname() const { return surname; }
    std::string getGender() const { return gender; }
    int getBirthYear() const { return birthYear; }
    std::string getInstrument() const { return instrument; }
    int getRating() const { return rating; }

    // Имитация концерта: наращивает рейтинг
    void performConcert() {
        int delta = rand() % 5 + 1; // от 1 до 5
        rating += delta;
    }

    // Вывод информации
    void printInfo() const {
        std::cout << std::setw(10) << std::left << name
            << std::setw(12) << surname
            << std::setw(10) << gender
            << std::setw(8) << birthYear
            << std::setw(12) << instrument
            << std::setw(8) << rating
            << std::endl;
    }

    // Сериализация
    void serialize() const {
        std::ofstream fout("musician.txt", std::ios::app);
        if (fout.is_open()) {
            fout << name << " " << surname << " " << gender << " "
                << birthYear << " " << instrument << " " << rating << "\n";
        }
        fout.close();
    }

    // Перегруженная сериализация
    void serialize(const std::string& filename) const {
        std::ofstream fout(filename, std::ios::app);
        if (fout.is_open()) {
            fout << name << " " << surname << " " << gender << " "
                << birthYear << " " << instrument << " " << rating << "\n";
        }
        fout.close();
    }

    // Десериализация
    void deserialize() {
        std::ifstream fin("musician.txt");
        if (fin.is_open()) {
            fin >> name >> surname >> gender >> birthYear >> instrument >> rating;
        }
        fin.close();
    }

    // Перегруженная десериализация
    void deserialize(const std::string& filename) {
        std::ifstream fin(filename);
        if (fin.is_open()) {
            fin >> name >> surname >> gender >> birthYear >> instrument >> rating;
        }
        fin.close();
    }
};

// Функция сортировки с приоритетом клавишников
bool compareMusicians(const Musician& a, const Musician& b) {
    bool aKey = (a.getInstrument() == "клавиши" || a.getInstrument() == "пианино" || a.getInstrument() == "синтезатор");
    bool bKey = (b.getInstrument() == "клавиши" || b.getInstrument() == "пианино" || b.getInstrument() == "синтезатор");

    if (aKey != bKey) return aKey > bKey; // клавишники первыми
    return a.getRating() > b.getRating(); // затем по рейтингу
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(nullptr));

    std::cout << "=== ЛАБОРАТОРНАЯ №2. Вариант 3: Класс МУЗЫКАНТ ===\n\n";

    // Три музыканта в стеке
    Musician m1, m2, m3;

    m1.setName("Иван");
    m1.setSurname("Петров");
    m1.setGender("М");
    m1.setBirthYear(1995);
    m1.setInstrument("гитара");
    m1.setRating(10);

    m2.setName("Анна");
    m2.setSurname("Сидорова");
    m2.setGender("Ж");
    m2.setBirthYear(1998);
    m2.setInstrument("клавиши");
    m2.setRating(12);

    m3.setName("Павел");
    m3.setSurname("Смирнов");
    m3.setGender("М");
    m3.setBirthYear(1990);
    m3.setInstrument("ударные");
    m3.setRating(8);

    // Один музыкант в куче
    Musician* m4 = new Musician("Мария", "Иванова", "Ж", 1997, "скрипка", 11);

    std::vector<Musician> musicians = { m1, m2, m3, *m4 };

    std::cout << "Начальные данные:\n";
    std::cout << std::setw(10) << "Имя" << std::setw(12) << "Фамилия"
        << std::setw(10) << "Пол" << std::setw(8) << "Год"
        << std::setw(12) << "Инструмент" << std::setw(8) << "Рейтинг\n";
    std::cout << "--------------------------------------------------------------\n";
    for (const auto& m : musicians)
        m.printInfo();

    // Имитация трёх концертов
    for (int concert = 1; concert <= 3; concert++) {
        std::cout << "\nКонцерт #" << concert << " — идёт голосование зрителей...\n";
        for (auto& m : musicians)
            m.performConcert();
    }

    // Сортировка
    std::sort(musicians.begin(), musicians.end(), compareMusicians);

    std::cout << "\nПосле трёх концертов (сортировка по клавишникам и рейтингу):\n";
    std::cout << std::setw(10) << "Имя" << std::setw(12) << "Фамилия"
        << std::setw(10) << "Пол" << std::setw(8) << "Год"
        << std::setw(12) << "Инструмент" << std::setw(8) << "Рейтинг\n";
    std::cout << "--------------------------------------------------------------\n";
    for (const auto& m : musicians)
        m.printInfo();

    // Сохранение в файл
    std::cout << "\nСохраняем данные в файл musician.txt...\n";
    for (const auto& m : musicians)
        m.serialize();

    delete m4;
    std::cout << "\nГотово.\n";
    return 0;
}