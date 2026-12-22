#include "battle.hpp"
#include "battle_log.hpp"
#include "game_setup.hpp"
#include "iaction_chooser.hpp"
#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <windows.h>

namespace
{
    void SetConsoleUTF8()
    {
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    }

    int ReadMenuChoice(int minVal, int maxVal)
    {
        while (true)
        {
            std::cout << "Выберите пункт [" << minVal << ".." << maxVal << "]: ";
            int choice = 0;
            if (!(std::cin >> choice))
            {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Введите число.\n";
                continue;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (choice < minVal || choice > maxVal)
            {
                std::cout << "Неверный пункт меню.\n";
                continue;
            }
            return choice;
        }
    }

    void OfferSaveLog()
    {
        std::cout << "\nСохранить результат боя в текстовый файл?\n"
                  << "1. Да\n"
                  << "0. Нет\n";
        int saveChoice = ReadMenuChoice(0, 1);
        if (saveChoice == 1)
        {
            std::cout << "Введите имя файла (например, battle_result.txt): ";
            std::string filename;
            std::getline(std::cin, filename);
            if (filename.empty())
            {
                filename = "battle_result.txt";
            }
            if (BattleLog::SaveToFile(filename))
            {
                std::cout << "Журнал боя успешно сохранён в файл: " << filename << "\n";
            }
            else
            {
                std::cout << "Не удалось открыть файл для записи.\n";
            }
        }
    }
}

int main()
{
    SetConsoleUTF8();

    while (true)
    {
        std::cout << "\n========================================\n"
                  << "        ПОШАГОВАЯ RPG-ДУЭЛЬ (1 на 1)    \n"
                  << "========================================\n"
                  << "1. Игрок против Компьютера (PvE)\n"
                  << "2. Игрок против Игрока (PvP)\n"
                  << "3. Показательный бой ботов (AI vs AI)\n"
                  << "0. Выход\n";

        int mode = ReadMenuChoice(0, 3);
        if (mode == 0)
        {
            std::cout << "Выход из игры.\n";
            break;
        }

        try
        {
            std::shared_ptr<BaseCharacter> fighter1;
            std::shared_ptr<BaseCharacter> fighter2;
            std::unique_ptr<IActionChooser> chooser1;
            std::unique_ptr<IActionChooser> chooser2;

            if (mode == 1)
            {
                fighter1 = CreateCharacterFromConsole("Игрок");
                fighter2 = CreateRandomBot("Компьютер");
                chooser1 = std::make_unique<ConsoleActionChooser>();
                chooser2 = std::make_unique<RandomActionChooser>();
            }
            else if (mode == 2)
            {
                fighter1 = CreateCharacterFromConsole("Игрок 1");
                fighter2 = CreateCharacterFromConsole("Игрок 2");
                chooser1 = std::make_unique<ConsoleActionChooser>();
                chooser2 = std::make_unique<ConsoleActionChooser>();
            }
            else
            {
                fighter1 = CreateRandomBot("Бот Альфа");
                fighter2 = CreateRandomBot("Бот Омега");
                chooser1 = std::make_unique<RandomActionChooser>();
                chooser2 = std::make_unique<RandomActionChooser>();
            }

            std::cout << "\n--- Характеристики участников ---\n";
            std::cout << *fighter1 << "\n" << *fighter2 << "\n";

            Battle battle(fighter1, fighter2, std::move(chooser1), std::move(chooser2));
            battle.Run();
            OfferSaveLog();
        }
        catch (const std::exception& ex)
        {
            std::cout << "Ошибка при подготовке боя: " << ex.what() << "\n";
        }
    }
}