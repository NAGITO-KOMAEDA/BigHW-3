#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <windows.h>
#include<random>
#include<cstdio>

const int NOTUSED = system("color 05");

std::random_device rd;
std::uniform_int_distribution<int> you_trying(0, 10);
std::uniform_int_distribution<int> you_trying2(0, 10);

struct Loot {
    std::string name;
    int cost;

    Loot(const std::string& name, const int& cost) {
        this->name = name;
        this->cost = cost;
    }
};

struct Equipment {
    std::string name_of_equipment;
    int count_of_use;

    Equipment(const std::string& name_of_equipment, const int& count_of_use) {
        this->name_of_equipment = name_of_equipment;
        this->count_of_use = count_of_use;
    }
};

std::vector<Loot> Museum;

class Player {
public:
    int money;
    int food;
    std::vector<Equipment> equipments;
    std::vector<Loot> inventory;

    Player(const int& money = 100, const int& food = 5) {
        this->money = money;
        this->food = food;
    }

    void AddLoot(const Loot& loot) {
        inventory.push_back(loot);
    }

    void ShowInfo() {
        std::cout << "Деньги - " << money << " евро, еда - " << food << "\n";
        std::cout << "Инструменты:\n";
        for (const Equipment& equipment : equipments) {
            std::cout << "- " << equipment.name_of_equipment << " (Прочность: " << equipment.count_of_use << ")\n";
        }
    }

    void SaveToFile(const std::string& filename, const std::vector<Loot>& Museum) const {
        std::ofstream file(filename);
        if (!file.is_open()) {
            std::cout << "Ошибка сохранения в файл :(\n";
            return;
        }
        file << money << " " << food << "\n";
        file << equipments.size() << "\n";
        for (const Equipment& equipment : equipments) {
            file << equipment.name_of_equipment << "\n" << equipment.count_of_use << "\n";
        }
        file << inventory.size() << "\n";
        for (const Loot& loot : inventory) {
            file << loot.name << "\n" << loot.cost << "\n";
        }
        file << Museum.size() << "\n";
        for (const Loot& loot : Museum) {
            file << loot.name << "\n" << loot.cost << "\n";
        }
        file.close();
    }

    void loadFromFile(const std::string& filename, std::vector<Loot>& Museum) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cout << "Файл сохранения не найден ;( Начинаем новую игру, путешественник! ^3^\n";
            return;
        }
        file >> money >> food;
        int Equipment_Count;
        if (!(file >> Equipment_Count)) {
            std::cout << "Ошибка чтения количества инструментов, не отчаивайся! ;(\n";
            return;
        }
        equipments.clear();
        file.ignore();
        for (int i = 0; i < Equipment_Count; ++i) {
            std::string name;
            int durability;
            if (!std::getline(file, name) or !(file >> durability)) {
                std::cout << "Ошибка чтения данных об инструменте, но сохраняй решимость! ;)\n";
                return;
            }
            file.ignore();
            equipments.emplace_back(name, durability);
        }

        int InventoryCount;
        if (!(file >> InventoryCount)) {
            std::cout << "Ошибка чтения инвентаря, видимо у тебя дырявый рюкзак, путешественник :0\n";
            return;
        }

        inventory.clear();
        file.ignore();
        for (int i = 0; i < InventoryCount; ++i) {
            std::string name;
            int cost;
            if (!std::getline(file, name) or !(file >> cost)) {
                std::cout << "Ошибка чтения предмета.\n";
                return;
            }
            file.ignore();
            inventory.emplace_back(name, cost);
        }

        int MuseumCount;
        if (!(file >> MuseumCount)) {
            std::cout << "Ошибка чтения инвентаря, видимо у тебя дырявый рюкзак, путешественник :0\n";
            return;
        }

        Museum.clear();
        file.ignore();
        for (int i = 0; i < MuseumCount; ++i) {
            std::string name;
            int cost;
            if (!std::getline(file, name) or !(file >> cost)) {
                std::cout << "Ошибка чтения музейной коллекции, видимо тут никого нет...\n";
                return;
            }
            file.ignore();
            Museum.emplace_back(name, cost);
        }
        file.close();
    }
};

class Expedition {
protected:
    std::string location;
    int cost;
    std::vector<Loot> PossibleLoot;

public:
    Expedition(const std::string& loc, const int& cost) {
        this->location = loc;
        this->cost = cost;
    }

    virtual std::string StartPhrase() const = 0 {}

    virtual Loot GenerateLoot() {
        std::uniform_int_distribution<int> gen_loot(0, PossibleLoot.size() - 1);
        int list_of_cost_of_loot[] = { 3, 7, 13, 15, 20, 30, 46, 70, 100, 243, 560 };
        std::uniform_int_distribution<int> list_of_cost_of_looot(0, 10);
        Loot found = PossibleLoot[gen_loot(rd)];
        found.cost = list_of_cost_of_loot[list_of_cost_of_looot(rd)];
        return found;
    }

    virtual bool Attempt(Loot& loot) {
        if (you_trying(rd) % 2 == 0) {
            std::cout << "К сожалению, вы сломали находку: " << loot.name << ".\n";
            return false;
        }
        std::cout << "Вы успешно добыли: " << loot.name << std::endl;
        return true;
    }

    int getCost() const {
        return cost;
    }

    std::string getLocation() const {
        return location;
    }

    void dig(Player& player) {
        int choice;
        std::cout << StartPhrase() << "\n";
        while (true) {
            player.ShowInfo();
            if (player.food <= 0) {
                std::cout << "У вас закончилась еда! Возвращаемся на базу...\n";
                Sleep(1000);
                break;
            }
            if (player.equipments.empty()) {
                std::cout << "Нет инструментов для раскопок!\n";
                break;
            }
            player.food--;
            player.equipments[0].count_of_use--;
            if (player.equipments[0].count_of_use <= 0) {
                std::cout << "Инструмент сломался!\n";
                player.equipments.erase(player.equipments.begin());
            }
            if (you_trying2(rd) % 2 != 0) {
                Loot found = GenerateLoot();
                std::cout << "Вы нашли: " << found.name << " (Цена: " << found.cost << " евро)\n";
                std::cout << "Попытаться добыть находку? :3 (1 - Да, 0 - Нет): ";
                std::cin >> choice;
                if (choice == 1) {
                    if (Attempt(found)) {
                        player.AddLoot(found);
                    }
                }
            }
            else {
                std::cout << "Ничего не удалось найти на этот раз T_T\n";
            }
            std::cout << "Хотите продолжить раскопки? :3 (1 - Да, 0 - Вернуться): ";
            std::cin >> choice;
            if (choice == 0) {
                break;
            }
        }
    }
};

class DesertExpedition : public Expedition {
public:
    DesertExpedition()
        : Expedition("Пустыня", 50) {
        PossibleLoot = { Loot("Окаменелые останки китов", 200), Loot("Глиняный горшок", 50), Loot("Череп неизвестного динозавра", 25), Loot("Свитки мёртвого моря", 500) };
    }

    std::string StartPhrase() const override {
        return "Остерегайтесь охотников на сокровища во время раскопок!";
    }
};

class OceanExpedition : public Expedition {
public:
    OceanExpedition()
        : Expedition("Берег океана", 40) {
        PossibleLoot = { Loot("Отпечатки растений", 20), Loot("Кораллы", 15), Loot("Брахиопод", 30), Loot("Примитивные головоногие", 80) };
    }

    std::string StartPhrase() const override {
        return "Вы наполняетесь решимостью поплавать после раскопок...!";
    }
};

class Store {
public:
    void BuyFood(Player& player) {
        int choice;

        std::cout << "\n~Магазин (еда)~\n";
        std::cout << "Баланс: " << player.money << " евро" << std::endl;
        std::cout << "Выберите еду для покупки:\n";
        std::cout << "1. Яблоко (восстанавливает: 10, стоимость: 10)\n";
        std::cout << "2. Хлеб (восстанавливает: 20, стоимость: 25)\n";
        std::cout << "3. Ирисково-коричный пирог (восстанавливает: 50, стоимость: 100)\n";
        std::cout << "Ваш выбор (Для возвращения напишите 0): ";
        std::cin >> choice;

        struct Food {
            std::string name;
            int eat;
            int cost;

            Food(const std::string& name, const int& eat, const int& cost) {
                this->name = name;
                this->eat = eat;
                this->cost = cost;
            }
        };

        Food foods[] = { {"Яблоко", 10, 10}, {"Хлеб", 20, 25}, {"Ирисково-коричный пирог", 50, 100} };

        if (choice < 0 or choice > 3) {
            std::cout << "Напишите число из диапазона!\n";
            return;
        }
        if (choice == 0) {
            std::cout << "Собираем денюжки обратно в кошелёк...\n";
            Sleep(1000);
            return;
        }

        Food selectedFood = foods[choice - 1];

        if (player.money < selectedFood.cost) {
            std::cout << "Не хватает денег на " << selectedFood.name << "\n";
            return;
        }
        player.money -= selectedFood.cost;
        player.food += selectedFood.eat;
        std::cout << "Вы купили " << selectedFood.name << ". Голод восстановлен на " << selectedFood.eat << ".\n";
    }

    void BuyEquipmentl(Player& player) {
        std::cout << "\n~Магазин (оборудование)~\n";
        std::cout << "Баланс: " << player.money << " евро" << std::endl;
        std::cout << "Выберите инструмент для покупки:\n";
        std::cout << "1. Кисточка (прочность: 10 стоимость: 15)\n";
        std::cout << "2. Лопата (прочность: 25, стоимость: 50)\n";
        std::cout << "3. Кирка (прочность: 40, стоимость: 80)\n";
        std::cout << "Ваш выбор (Для возвращения напишите 0): ";

        int choice;
        std::cin >> choice;

        struct Equipment {
            std::string name_of_equipment;
            int count_of_use;
            int cost_of_equipment;

            Equipment(const std::string& name_of_equipment, const int& count_of_use, const int& cost_of_equipment) {
                this->name_of_equipment = name_of_equipment;
                this->count_of_use = count_of_use;
                this->cost_of_equipment = cost_of_equipment;
            }
        };

        Equipment equipments[] = { {"Кисточка", 10, 15}, {"Лопата", 25, 50}, {"Кирка", 40, 80} };

        if (choice < 0 or choice > 3) {
            std::cout << "Напишите число из диапазона!\n";
            return;
        }
        if (choice == 0) {
            std::cout << "Собираем денюжки обратно в кошелёк...\n";
            Sleep(1000);
            return;
        }

        Equipment selectedTool = equipments[choice - 1];

        if (player.money < selectedTool.cost_of_equipment) {
            std::cout << "Не хватает денег на " << selectedTool.name_of_equipment << "\n";
            return;
        }
        player.money -= selectedTool.cost_of_equipment;
        player.equipments.emplace_back(selectedTool.name_of_equipment, selectedTool.count_of_use);
        std::cout << "Вы купили " << selectedTool.name_of_equipment << ".\n";
    }

    void SellLoot(Player& player) {
        while (true) {
            if (player.inventory.empty()) {
                std::cout << "У вас нет предметов для продажи.\n";
                break;
            }
            std::cout << "Ваш инвентарь:\n";
            for (int i = 0; i < player.inventory.size(); ++i) {
                std::cout << i + 1 << ". " << player.inventory[i].name
                    << " (цена: " << player.inventory[i].cost << " евро)\n";
            }
            std::cout << "Напишите номер предмета, который хотите продать. Напишите 0, если хотите выйти назад.\n";

            int choice;
            std::cin >> choice;

            if (choice == 0) {
                std::cout << "Пока вы складываете вещи обратно в инвентарь, ваше сердце наполняется решимостью...\n";
                Sleep(1000);
                return;
            }
            else if (choice > 0 and choice <= (player.inventory.size())) {
                player.money += player.inventory[choice - 1].cost;
                std::cout << "Вы продали: " << player.inventory[choice - 1].name << " за " << player.inventory[choice - 1].cost << " евро\n";
                Museum.push_back(player.inventory[choice - 1]);
                player.inventory.erase(player.inventory.begin() + (choice - 1));
            }
            else {
                std::cout << "Напишите число из диапазона!\n";
            }
        }
    }
};

class Game {
    Player player;
    std::vector<std::unique_ptr<Expedition>> expeditions;
    const std::string saveFile = "save.txt";

public:
    Game() : player() {
        expeditions.push_back(std::make_unique<DesertExpedition>());
        expeditions.push_back(std::make_unique<OceanExpedition>());
        player.loadFromFile(saveFile, Museum);
    }

    ~Game() {
        player.SaveToFile(saveFile, Museum);
        std::cout << "Игра сохранена. До скорых встреч!\n";
    }

    void VisitMuseum() {
        while (true) {
            std::cout << "\n~Музей~\n";
            std::cout << "1. Полный список предметов музея\n";
            std::cout << "2. Вернуться назад\nВаш выбор: ";

            int choice;
            std::cin >> choice;

            switch (choice) {
            case 1:
                ShowAllMuseumLoot();
                break;
            case 2:
                return;
            default:
                std::cout << "Напишите число из диапазона!\n";
            }
        }
    }

    void ShowAllMuseumLoot() {
        if (Museum.empty()) {
            std::cout << "В музее пока нет предметов.\n";
            return;
        }
        std::cout << "\nПолный список предметов в музее:\n";
        for (int i = 0; i < Museum.size(); ++i) {
            std::cout << i + 1 << ". " << Museum[i].name << " (Цена: " << Museum[i].cost << " евро)\n";
        }
    }

    void Run() {
        while (player.money > 0) {
            player.SaveToFile(saveFile, Museum);
            std::cout << "~База~\n1. Экспедиция\n2. Магазин\n3. Музей\n4. Обо мне\n0. Выйти\nВаш выбор: ";
            int choice;
            std::cin >> choice;
            switch (choice) {
            case 1:
                GoToExpedition();
                break;
            case 2:
                VisitStore();
                break;
            case 3:
                VisitMuseum();
                break;
            case 4:
                player.ShowInfo();
                break;
            case 0:
                return;
            default:
                std::cout << "Неверный выбор.\n";
            }
        }
        std::cout << "У вас закончились деньги, вы проиграли :(! (Сохраняйте решимость и попробуйте снова!)\n";
        remove("save.txt");
        exit(0);
    }

    void CreateNewGame() {
        player = Player();
        Museum.clear();
        player.SaveToFile(saveFile, Museum);
    }

    void GoToExpedition() {
        std::cout << "Доступные экспедиции:\n";
        for (int i = 0; i < expeditions.size(); ++i) {
            std::cout << i + 1 << ". " << expeditions[i]->getLocation() << " (Стоимость: " << expeditions[i]->getCost() << ")\n";
        }

        int choice;
        std::cin >> choice;

        if (choice < 1 or choice > expeditions.size()) {
            std::cout << "Неверный выбор.\n";
            return;
        }
        std::unique_ptr<Expedition>& expedition = expeditions[choice - 1];
        if (player.money < expedition->getCost()) {
            std::cout << "Не хватает денег для экспедиции :(\n";
            return;
        }
        player.money -= expedition->getCost();
        expedition->dig(player);
    }

    void VisitStore() {
        Store store;
        std::cout << "~Магазин~\n1. Купить еду\n2. Купить инструмент\n3. Продать находки\nВаш выбор: ";
        int choice;
        std::cin >> choice;

        switch (choice) {
        case 1:
            store.BuyFood(player);
            break;
        case 2:
            store.BuyEquipmentl(player);
            break;
        case 3:
            store.SellLoot(player);
            break;
        default:
            std::cout << "Напишите число из диапазона!\n";
        }
    }
};

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "RUS");
    Game game;
    game.Run();
    return 0;
}