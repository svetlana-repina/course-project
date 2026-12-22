using System;

namespace RpgBattleSystem
{
    public class Battle
    {
        private readonly BaseCharacter _fighter1;
        private readonly BaseCharacter _fighter2;
        private readonly TurnQueue<BaseCharacter> _turnQueue = new();
        private int _turnCount;
        private IActionChooser _chooser1;
        private IActionChooser _chooser2;
        private const int MaxTurns = 50;

        public Battle(BaseCharacter f1, BaseCharacter f2)
            : this(f1, f2, new ConsoleActionChooser(), new ConsoleActionChooser())
        {}

        public Battle(BaseCharacter f1, BaseCharacter f2, IActionChooser c1, IActionChooser c2)
        {
            if (f1 == null || f2 == null)
            {
                throw new ArgumentNullException("Оба участника боя должны быть заданы.");
            }
            _fighter1 = f1;
            _fighter2 = f2;
            _chooser1 = c1;
            _chooser2 = c2;

            _turnQueue.Add(_fighter1);
            _turnQueue.Add(_fighter2);

            Console.WriteLine($"Начался бой между {_fighter1.Name} и {_fighter2.Name}");
            var first = _turnQueue.PeekNext();
            Console.WriteLine($"Первым ходит {first?.Name} (эффективная ловкость: {first?.GetEffectiveAgility()})");
        }

        public void SetChoosers(IActionChooser c1, IActionChooser c2)
        {
            if (c1 != null) _chooser1 = c1;
            if (c2 != null) _chooser2 = c2;
        }

        public BaseCharacter? GetWinner()
        {
            if (!IsFinished()) return null;
            bool f1Alive = _fighter1.IsAlive();
            bool f2Alive = _fighter2.IsAlive();
            if (f1Alive == f2Alive) return null;
            return f1Alive ? _fighter1 : _fighter2;
        }

        public bool IsFinished() => !_fighter1.IsAlive() || !_fighter2.IsAlive() || _turnCount >= MaxTurns;

        public int GetTurnCount() => _turnCount;

        public void PerformTurn()
        {
            if (IsFinished())
            {
                Console.WriteLine("Бой уже завершён");
                return;
            }

            var actor = _turnQueue.PopNext()!;
            var target = ReferenceEquals(actor, _fighter1) ? _fighter2 : _fighter1;
            var chooser = ReferenceEquals(actor, _fighter1) ? _chooser1 : _chooser2;

            _turnCount++;
            Console.WriteLine($"\n-------- Ход {_turnCount} ({actor.Name}) --------");

            while (true)
            {
                ActionType action = chooser.ChooseAction(actor);
                try
                {
                    switch (action)
                    {
                        case ActionType.Attack: actor.Attack(target); break;
                        case ActionType.Skill:  actor.UseSkill(target); break;
                        case ActionType.Skip:   actor.SkipTurn(); break;
                    }
                    break;
                }
                catch (Exception error) when (error is NotEnoughMana or NotEnoughStamina)
                {
                    if (chooser.IsInteractive)
                    {
                        Console.WriteLine($"{error.Message}. Выберите другое действие!");
                    }
                    else
                    {
                        Console.WriteLine($"{error.Message}, поэтому пропускает ход.");
                        actor.SkipTurn();
                        break;
                    }
                }
                catch (Exception error)
                {
                    Console.WriteLine($"Ошибка: {error.Message}");
                    break;
                }
            }
        }

        public void Run()
        {
            BattleLog.SetTitle($"{_fighter1.Name} vs {_fighter2.Name}");
            BattleLog.Log($"Бой начался: {_fighter1.Name} против {_fighter2.Name}");

            while (!IsFinished())
            {
                Console.WriteLine($"\n[Состояние] {_fighter1.Name}: {_fighter1.Health} HP | {_fighter2.Name}: {_fighter2.Health} HP");
                PerformTurn();
            }

            Console.WriteLine("\n================ ИТОГ БОЯ ================");
            PrintWinner();
            BattleLog.LogResult(GetWinner());
            BattleLog.PrintBattleLog();
        }

        public void PrintWinner()
        {
            if (!IsFinished())
            {
                Console.WriteLine("Бой ещё не закончен");
                return;
            }
            var winner = GetWinner();
            if (winner != null)
            {
                int winnerTurns = (_turnCount + 1) / 2;
                Console.WriteLine($"{winner.Name} победил за {winnerTurns} своих ходов (всего ходов в бою: {_turnCount})!");
            }
            else if (_turnCount >= MaxTurns)
            {
                Console.WriteLine($"Ничья! Достигнут лимит в {MaxTurns} ходов.");
            }
            else
            {
                Console.WriteLine("Ничья. Оба бойца пали в бою.");
            }
        }
    }
}