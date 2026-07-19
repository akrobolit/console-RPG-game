#include <iostream>
#include <string>
#include <fstream>
#include <windows.h>

using namespace std;
class Item;

class Unit
{
public:
    void virtual Attack(Unit& target) {};
    void virtual TakeDamage(int dmg) {};
    void virtual Die() {};
    void virtual Healing(int value) {};

    int virtual GetRewardExp() { return 0; };
    virtual Item* GetDropItem() { return nullptr; };

    virtual ~Unit() = default;

    bool is_dead()
    {
        return Health == 0;
    }

    string Name;
    int Health;
    int MaxHealth;
    int Damage;
};

class Item
{
public:
    string Name; // Название предмета
    string Description; // Описание предмета
    string ClassItem; // Подкласс предметов
    int Count; // Количество предметов в стаке
    int Value; // Универсальное поле для взимодействия

    Item()
    {
        Name = "";
        Description = "";
        Count = 0;
        Value = 0;
    }
    
    Item(string name, string description, int count, int value)
    {
        Name = name;
        Description = description;
        Count = count;
        Value = value;
    }
    void PrintItem()
    {
        cout << "----Предмет----" << endl
            << "Название : " << Name << endl
            << "Описание : " << Description << endl
            << "Количество : " << Count << endl
            << "--------------" << endl;
    }

    void virtual Use(Unit& target) {};
    virtual Item* clone() const { return new Item(*this); }
};

class ElexirHeal : public Item
{
public:
    ElexirHeal() : Item("Элексир исцеления", "Востонавливает 50 HP", 1, 50)
    {
        ClassItem = "ElexirHeal";
    }
    ElexirHeal(int count) : ElexirHeal()
    {
        Count = count;
    }
    
    void Use(Unit& target) override
    {
        if (Count > 0)
        {
            target.Healing(Value);
            Count--;

        }
    }
    Item* clone() const override { return new ElexirHeal(*this); }
};

class ElexirDamage: public Item
{
public:
    ElexirDamage(): Item("Элексир Урона", "Увеличивает урона на 10ед", 1, 10)
    {
        ClassItem = "ElexirDamage";
    }

    ElexirDamage(int count): ElexirDamage()
    {
        Count = count;
    }

    void Use(Unit& target) override
    {
        if (Count > 0)
        {
            cout << "Увеличен урон на " << Value << " едениц";
            target.Damage += Value;
            Count--;
        }
    }
    Item* clone() const override { return new ElexirDamage(*this); }

private:

};


class Goblin : public Unit
{
public:
    int ChanceDropLoot = 20;
    int RewardExp = 650;

    ElexirHeal* itemDrop = new ElexirHeal();
    ~Goblin()
    {
        if (itemDrop != nullptr)
        {
            delete itemDrop;
        }
    }

    Goblin()
    {
        MaxHealth = Health = 100;
        Name = "Гоблин";
        Damage = 10;
    }
    Goblin(string name, int health, int damage)
    {
        Name = name;
        MaxHealth = Health = health;
        Damage = damage;
    }

    void Attack(Unit& target) override
    {
        cout << Name << " атакует " << target.Name << endl;
        target.TakeDamage(Damage);
    }

    void TakeDamage(int dmg) override
    {
        cout << Name << " получил урон " << dmg << endl << endl;
        Health = (Health - dmg <= 0) ? 0 : Health - dmg;
    }

    void TakeDamage(int dmg, string Enemy)
    {
        cout << Name << " получил урон " << dmg << " от " << Enemy << endl << endl;
        Health = (Health - dmg <= 0) ? 0 : Health - dmg;
    }

    void Die() override
    {
        cout << "Гоблин " << Name << " умер!" << endl;
    }

    void Healing(int value) override
    {
        Health = (Health + value >= MaxHealth) ? MaxHealth : Health + value;
    }

    Item* GetDropItem() override
    {
        return itemDrop;
    }
    int GetRewardExp() override
    {
        return RewardExp;
    }

};

class Ogr : public Unit
{
public:
    int ChanceDropLoot = 20;
    int RewardExp = 650;

    ElexirDamage* itemDrop = new ElexirDamage();
    ~Ogr()
    {
        if (itemDrop != nullptr)
        {
            delete itemDrop;
        }
    }

    Ogr()
    {
        MaxHealth = Health = 150;
        Name = "Большой ОГР";
        Damage = 13;
    }
    Ogr(string name, int health, int damage)
    {
        Name = name;
        MaxHealth = Health = health;
        Damage = damage;
    }

    void Attack(Unit& target) override
    {
        cout << Name << " атакует " << target.Name << endl;
        target.TakeDamage(Damage);
    }

    void TakeDamage(int dmg) override
    {
        cout << Name << " получил урон " << dmg << endl << endl;
        Health = (Health - dmg <= 0) ? 0 : Health - dmg;
    }

    void TakeDamage(int dmg, string Enemy)
    {
        cout << Name << " получил урон " << dmg << " от " << Enemy << endl << endl;
        Health = (Health - dmg <= 0) ? 0 : Health - dmg;
    }

    void Die() override
    {
        cout << "Огр " << Name << " умер!" << endl;
    }

    void Healing(int value) override
    {
        Health = (Health + value >= MaxHealth) ? MaxHealth : Health + value;
    }

    Item* GetDropItem() override
    {
        return itemDrop;
    }
    int GetRewardExp() override
    {
        return RewardExp;
    }
};

class Player : public Unit
{
public:
    int Experience = 0;
    int Level = 0;
    int ShieldValue = 0;
    static const int SIZE_INVENTORY = 10;
    Item* inventory[SIZE_INVENTORY];
    Item* NULLITEML = new Item;

    Player& operator =(const Player& other)
    {
        if (this == &other) return *this;

        // Очищаем старое
        for (int i = 0; i < this->SIZE_INVENTORY; i++) {
            if (this->inventory[i] != nullptr && this->inventory[i] != this->NULLITEML) {
                delete this->inventory[i];
            }
        }

        // Выделяем новую память для пустышки
        if (this->NULLITEML != nullptr) delete this->NULLITEML;
        this->NULLITEML = new Item(*(other.NULLITEML));

        // Копируем предметы
        for (int i = 0; i < this->SIZE_INVENTORY; i++) {
            if (other.inventory[i] == other.NULLITEML) {
                this->inventory[i] = this->NULLITEML;
            }
            else if (other.inventory[i] != nullptr) {
                this->inventory[i] = other.inventory[i]->clone(); // Создается новый объект в памяти!
            }
            else {
                this->inventory[i] = nullptr;
            }
        }

        // Копируем характеристики
        this->Name = other.Name;
        this->Health = other.Health;
        this->MaxHealth = other.MaxHealth;
        this->Experience = other.Experience;
        this->Damage = other.Damage;
        this->Level = other.Level;

        return *this;
    }

    ~Player()
    {
        for (int i = 0; i < SIZE_INVENTORY; i++)
        {
            if (inventory[i] != nullptr && inventory[i] != NULLITEML)
            {
                delete inventory[i];
                inventory[i] = nullptr;
            }
        }
        if (NULLITEML != nullptr)
        {
            delete NULLITEML;
            NULLITEML = nullptr;
        }
    }

    Player()
    {
        for (int i = 0; i < SIZE_INVENTORY; i++)
        {
            inventory[i] = NULLITEML;
        }
        inventory[0] = new ElexirHeal(1);

        MaxHealth = Health = 150;
        Name = "Игрок";
        Damage = 15;
    }

    Player(string name, int health, int damage) : Player()
    {
        Name = name;
        MaxHealth = Health = health;
        Damage = damage;
    }

    void Attack(Unit& target) override
    {
        cout << Name << " атакует " << target.Name << endl;
        target.TakeDamage(Damage);
    }

    void Shield()
    {
        ShieldValue = Damage / 2;
        cout << "Делаем оборонительную стойку!\nБлокируем до " << ShieldValue << " урона" << endl;
    }

    void UnShield()
    {
        ShieldValue = 0;
    }

    bool isShield()
    {
        return ShieldValue > 0;
    }

    void TakeDamage(int dmg) override
    {
        if (isShield())
        {
            dmg = (dmg - ShieldValue <= 0)? 0: dmg - ShieldValue;
        }
        cout << Name << " получил урон " << dmg << endl;
        Health = (Health - dmg <= 0) ? 0 : Health - dmg;

        UnShield();
    }

    void TakeDamage(int dmg, string Enemy)
    {
        if (isShield())
        {
            dmg = (dmg - ShieldValue <= 0) ? 0 : dmg - ShieldValue;
        }

        cout << Name << " получил урон " << dmg << " от " << Enemy << endl;
        Health = (Health - dmg <= 0) ? 0 : Health - dmg;

        UnShield();
    }

    void Die() override
    {
        cout << "Игрок " << Name << " умер" << endl;
        cout << "Проигрыш!!!!!!!!!!!!!!!!!!!!!!!" << endl;
    }

    void Healing(int value) override
    {
        Health = (Health + value >= MaxHealth) ? MaxHealth : Health + value;
    }

    void TakeExperience(int exp)
    {
        cout << "Получено :" << exp << " очков опыта" << endl;
        Experience += exp;
        LevelUp();
    }

    void TakeItem(Item* item)
    {
        bool sucsess = false;
        for (int i = 0; i < SIZE_INVENTORY; i++)
        {
            if (inventory[i]->Name == item->Name)
            {
                inventory[i]->Count += item->Count;
                sucsess = true;
                break;
            }
            if (inventory[i]->Name == "")
            {
                inventory[i] = item;
                sucsess = true;
                break;
            }
        }
        if (sucsess)
        {
            cout << "Получен предмет " << item->Name << " x" << item->Count << endl;
        }
        else
        {
            cout << "Не удалось получить предмет!" << endl;
        }
    }


    void LevelUp()
    {
        while (Experience >= 100)
        {
            Experience -= 100;
            Level++;
            cout << "Повышен уровень, текущий уровень: " << Level << endl;
        }
    }

    void PrintInventory()
    {
        cout << "=====Инвентарь=====" << endl;
        for (int i = 0; i < SIZE_INVENTORY; i++)
        {
            if (inventory[i]->Name != "")
            {
                cout << "Ячейка :" << i << endl;
                inventory[i]->PrintItem();
            }
            
        }
        cout << "===================" << endl;
    }

    void UseInventorySlot(int indexSlot)
    {
        inventory[indexSlot]->Use(*this);
        if (inventory[indexSlot]->Count == 0)
        {
            if (inventory[indexSlot] != nullptr && inventory[indexSlot] != NULLITEML)
            {
                delete inventory[indexSlot];
                inventory[indexSlot] = NULLITEML;
            }
        }
    }

    void Print()
    {
        cout << "======Статистика игрока======" << endl;

        cout << "Имя:      \t" << Name << endl;
        cout << "Здоровье: \t" << Health << endl;
        cout << "Урон:     \t" << Damage << endl;
        cout << "Опыт:     \t" << Experience << endl;
        cout << "Уровень:  \t" << Level << endl;

        cout << "=============================" << endl;
    }
    Item* GetDropItem() override
    {
        return nullptr;
    }

    void Save(string path)
    {
        if (path.length() <=3)
        {
            cout << endl << "Ошибка пути сохранения!" << endl;
            return;
        }
        fstream PlayerSave;

        PlayerSave.exceptions(fstream::failbit | fstream::badbit);

        try
        {
            PlayerSave.open(path, fstream::out);
        }
        catch (const fstream::failure& ex)
        {
            cout << "Ошибка открытия сохранений: " << ex.what() << endl;
            cout << "Код: " << ex.code();
        }

        PlayerSave << this;

        PlayerSave.close();

        cout << "Персонаж сохранен!" << endl << endl;
    }

    void LoadSave(string path)
    {
        if (path.length() <= 3)
        {
            cout << endl << "Ошибка пути сохранения!" << endl;
            return;
        }

        fstream PlayerSave;

        PlayerSave.exceptions(fstream::failbit | fstream::badbit);

        try
        {
            PlayerSave.open(path, fstream::in);
        }
        catch (const fstream::failure& ex)
        {
            cout << "Ошибка открытия файла для загрузки сохранений: " << ex.what() << endl;
            cout << "Код: " << ex.code();
        }

        // отключаем проверку исключений
        PlayerSave.exceptions(fstream::goodbit);

        PlayerSave >> this;

        PlayerSave.close();

        cout << "Персонаж успешно загружен!" << endl << endl;
    }
    friend fstream& operator<<(fstream& f, const Player* player);
    friend fstream& operator>>(fstream& f, Player& player);
    friend fstream& operator>>(fstream& f, Player* player);
};

Unit* GetRandomUnit()
{
    int random = rand() % 100;

    if (random < 65)
    {
        return new Goblin();
    }

    if (random >= 65)
    {
        return new Ogr();
    }
    //return new Ogr();
}

Item* CreateItemForName(string& classItem, int count)
{
    if (classItem == "ElexirHeal")
    {
        return new ElexirHeal(count);
    }

    if (classItem == "ElexirDamage")
    {
        return new ElexirDamage(count);
    }

    return nullptr;
}

fstream& operator<<(fstream& f, const Player* player)
{
    f << "Сохранение ";
    f << player->Name << " " << player->MaxHealth << " " << player->Health << " " << player->Damage << " " << player->Experience << " "
        << player->Level << "\n";
    for (int i = 0; i < player->SIZE_INVENTORY; i++)
    {
        if (player->inventory[i] != player->NULLITEML)
        {
            f << player->inventory[i]->ClassItem << " " << player->inventory[i]->Count << " ";
        }
    }
    return f;
}

fstream& operator>>(fstream& f, Player* player)
{   
    string DEBUG;
    if (!(f >> DEBUG))
    {
        return f;
    }

    f >> player->Name >> player->MaxHealth >> player->Health >> player->Damage >> player->Experience >> player->Level;

    for (int i = 0; i < player->SIZE_INVENTORY; i++)
    {
        if (player->inventory[i] != player->NULLITEML)
        {
            delete player->inventory[i];
            player->inventory[i] = nullptr;
        }
        else
        {
            player->inventory[i] = nullptr;
        }
    }

    for (int i = 0; i < player->SIZE_INVENTORY; i++)
    {
        string classItem = "";
        int count = 0;
        if (f >> classItem >> count)
        {
            if (classItem == "")
            {
                player->inventory[i] = player->NULLITEML;
            }
            else
            {
                player->inventory[i] = CreateItemForName(classItem, count);
            }
        }
        else
        {
            player->inventory[i] = player->NULLITEML;
        }
    }

    return f;
}

fstream& operator>>(fstream& f, Player& player)
{
    if (f.eof())
    {
        return f;
    }
    f >> player.Name >> player.MaxHealth >> player.Health >> player.Damage >> player.Experience >> player.Level;

    for (int i = 0; i < player.SIZE_INVENTORY; i++)
    {
        if (player.inventory[i] != player.NULLITEML)
        {
            player.inventory[i]->~Item();
            player.inventory[i] = nullptr;
        }
        else
        {
            player.inventory[i] = nullptr;
        }
    }

    for (int i = 0; i < player.SIZE_INVENTORY; i++)
    {
        string classItem;
        int count;
        f >> classItem >> count;
        if (classItem == "" || classItem == " ")
        {
            player.inventory[i] = player.NULLITEML;
        }
        else
        {
            player.inventory[i] = CreateItemForName(classItem, count);
        }
        

        //f >> player.inventory[i]->Name >> player.inventory[i]->Count;
    }
    return f;
}


// Нужно или делать все переменные не динамические в памяти или писать функции сохраниения
int main()
{
    //setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    string PATH = "PlayerSave.txt";
    int takeGame;
    Player player_1("Артас", 120, 15);

    cout << "Добро пожаловать в рпг игру!" << endl
        << "1.Создать персонажа" << endl
        << "2.Загрузить сохранение" << endl;
    cin >> takeGame;
    switch (takeGame)
    {
    case 1:
    {
        string NamePlayer;
        cout << "==Создание персонажа==" << endl;

        cout << "Введите имя персонажа: ";
        cin >> NamePlayer;
        player_1.Name = NamePlayer;
        break;
    }
    case 2:
    {
        player_1.LoadSave(PATH);
        break;
    }
    default:
        break;
    }

    // Раунды игры
    while (!player_1.is_dead())
    {
        cout << endl << "1.Пойти в лес" << endl
            << "2.Открыть инвентарь" << endl
            << "3.Посмотреть статистику" << endl
            << "4.Выход и сохранить" << endl;

        int Select;
        cin >> Select;

        switch (Select)
        {
        case 1:
        {
            Unit *enemy = GetRandomUnit();

            cout << "Вы встретили " << enemy->Name << endl;

            while (!player_1.is_dead() && !enemy->is_dead())
            {
                cout << endl << "Выберите действие:" << endl
                    << "1.Атаковать" << endl
                    << "2.Защищаться" << endl
                    << "3.Сбежать" << endl;

                int select_les;
                cin >> select_les;
                switch (select_les)
                {
                case 1:
                {
                    
                    player_1.Attack(*enemy);

                    if (enemy->is_dead())
                    {
                        enemy->Die();
                        player_1.TakeExperience(100);

                        player_1.TakeItem(enemy->GetDropItem());
                        break;
                    }

                    enemy->Attack(player_1);

                    if (player_1.is_dead())
                    {
                        player_1.Die();
                        break;
                    }
                    break;
                }
                case 2:
                {
                    player_1.Shield();

                    enemy->Attack(player_1);

                    if (player_1.is_dead())
                    {
                        player_1.Die();
                        break;
                    }

                    break;
                }
                case 3:
                {
                    cout << endl << "Вы сбегаете из леса" << endl;
                    enemy->Attack(player_1);
                    break;
                }
                default:
                    break;
                }
            }

            delete enemy;

            break;
        }
        case 2:
        {
            player_1.PrintInventory();

            cout << "Выход 99" << endl;
            cout << "Использовать ячейку:";
            int select_item;
            cin >> select_item;
            
            if (select_item < 0 || select_item >= 10)
            {
                select_item = 99;
            }

            if (select_item == 99)
            {
                break;
            }

            player_1.UseInventorySlot(select_item);
            break;
        }
        case 3:
        {
            player_1.Print();
            break;
        }
        case 4:
        {
            player_1.Save(PATH);
            return 0;
        }
        default:
            break;
        }
    }
}
