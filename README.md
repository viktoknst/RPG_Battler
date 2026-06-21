# RPG Battler

Конзолна C++ игра за ООП практикум.

## Какво има в проекта

- Регистрация на потребител
- Вход и изход от профил
- Повече от един герой към потребител
- Битка между двама регистрирани потребители
- Случайно избран първи ход
- Атака и използване на предмет
- Типове герои: Warrior, Mage, Archer
- Специални способности на героите
- Предмети: Healing Potion, Blade, Mirror, Ray, Shield
- Покупка на герои, предмети и нива чрез XP
- Общо спечелено XP и налично XP
- Брой битки, победи и процент победи
- Ранглиста по победи, общо XP и процент победи
- Запис и зареждане от файл

## Структура

```text
RPG_Battler/
  main.cpp
  include/
    DataStore.h
    Game.h
    Item.h
    PlayerCharacter.h
    User.h
  src/
    DataStore.cpp
    Game.cpp
    Item.cpp
    PlayerCharacter.cpp
    User.cpp
  data/
    users.txt
  .vscode/
    tasks.json
```

## Стартиране във VS Code

1. Отвори папката `RPG_Battler` във VS Code.
2. Увери се, че имаш инсталиран `g++`.
3. Натисни `Ctrl + Shift + B`.
4. Ще се създаде файл `rpg_battler.exe`.
5. Стартирай го от терминала:

```bash
./rpg_battler.exe
```

В PowerShell на Windows може да се наложи:

```powershell
.\rpg_battler.exe
```

## Ръчна компилация

```bash
g++ -std=c++11 -Iinclude main.cpp src/DataStore.cpp src/Game.cpp src/Item.cpp src/PlayerCharacter.cpp src/User.cpp -o rpg_battler.exe
./rpg_battler.exe
```

## Данни

Данните се пазят в:

```text
data/users.txt
```

При стартиране програмата автоматично зарежда последното записано състояние. След регистрация, покупки и битки програмата записва промените във файла.

## Важно

Потребителските имена, паролите и имената на героите трябва да са без интервали, защото файлът за запис използва текстов формат с разделяне по интервали.