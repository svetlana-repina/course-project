using System;
using RpgBattleSystem;

class Program
{
    static int ReadMenuChoice(int minVal, int maxVal)
    {
        while (true)
        {
            Console.Write($"Выберите пункт [{minVal}..{maxVal}]: ");
            if (int.TryParse(Console.ReadLine(), out int choice) && choice >= minVal && choice <= maxVal)
            {
                return choice;
            }
            Console.WriteLine("Неверный пункт меню.");
        }
    }

    static void OfferSaveLog()
    {
        Console.WriteLine("\nСохранить результат боя в текстовый файл?\n1. Да\n0. Нет");
        if (ReadMenuChoice(0, 1) == 1)
        {
            Console.Write("Введите имя файла (например, battle_result.txt): ");
            string? filename = Console.ReadLine();
            if (string.IsNullOrWhiteSpace(filename))
            {
                filename = "battle_result.txt";
            }
            if (BattleLog.SaveToFile(filename.Trim()))
            {
                Console.WriteLine($"Журнал боя успешно сохранён в файл: {filename.Trim()}");
            }
            else
            {
                Console.WriteLine("Не удалось открыть файл для записи.");
            }
        }
    }

    static void Main()
    {
        Console.OutputEncoding = System.Text.Encoding.UTF8;

        while (true)
        {
            Console.WriteLine("\n========================================");
            Console.WriteLine("        ПОШАГОВАЯ RPG-ДУЭЛЬ (1 на 1)    ");
            Console.WriteLine("========================================");
            Console.WriteLine("1. Игрок против Компьютера (PvE)");
            Console.WriteLine("2. Игрок против Игрока (PvP)");
            Console.WriteLine("3. Показательный бой ботов (AI vs AI)");
            Console.WriteLine("0. Выход");

            int mode = ReadMenuChoice(0, 3);
            if (mode == 0)
            {
                Console.WriteLine("Выход из игры.");
                break;
            }

            try
            {
                BaseCharacter fighter1, fighter2;
                IActionChooser chooser1, chooser2;

                if (mode == 1)
                {
                    fighter1 = GameSetup.CreateCharacterFromConsole("Игрок");
                    fighter2 = GameSetup.CreateRandomBot("Компьютер");
                    chooser1 = new ConsoleActionChooser();
                    chooser2 = new RandomActionChooser();
                }
                else if (mode == 2)
                {
                    fighter1 = GameSetup.CreateCharacterFromConsole("Игрок 1");
                    fighter2 = GameSetup.CreateCharacterFromConsole("Игрок 2");
                    chooser1 = new ConsoleActionChooser();
                    chooser2 = new ConsoleActionChooser();
                }
                else
                {
                    fighter1 = GameSetup.CreateRandomBot("Бот Альфа");
                    fighter2 = GameSetup.CreateRandomBot("Бот Омега");
                    chooser1 = new RandomActionChooser();
                    chooser2 = new RandomActionChooser();
                }

                Console.WriteLine("\n--- Характеристики участников ---");
                Console.WriteLine(fighter1);
                Console.WriteLine(fighter2);

                var battle = new Battle(fighter1, fighter2, chooser1, chooser2);
                battle.Run();
                OfferSaveLog();
            }
            catch (Exception ex)
            {
                Console.WriteLine($"Ошибка при подготовке боя: {ex.Message}");
            }
        }
    }
}