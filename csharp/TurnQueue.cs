using System;
using System.Collections.Generic;
using System.Linq;

namespace RpgBattleSystem
{
    public class TurnQueue<T> where T : BaseCharacter
    {
        private readonly LinkedList<T> _fighters = new();

        public void Add(T fighter)
        {
            if (fighter is null)
            {
                return;
            }
            _fighters.AddLast(fighter);

            var sorted = _fighters.OrderByDescending(f => f.GetEffectiveAgility()).ToList();
            _fighters.Clear();
            foreach (var item in sorted)
            {
                _fighters.AddLast(item);
            }
        }

        public bool IsEmpty() => _fighters.Count == 0;
        public int Size() => _fighters.Count;

        public T? PeekNext() => _fighters.First?.Value;

        public T? PopNext()
        {
            if (_fighters.First is null)
            {
                return null;
            }
            var next = _fighters.First;
            _fighters.RemoveFirst();
            _fighters.AddLast(next);
            return next.Value;
        }

        public T? PopUnique()
        {
            if (_fighters.First is null)
            {
                return null;
            }
            var next = _fighters.First.Value;
            _fighters.RemoveFirst();
            return next;
        }

        public void RemoveDead()
        {
            var first = _fighters.First;
            while (first is not null)
            {
                var next = first.Next;
                if (first.Value is null || !first.Value.IsAlive())
                {
                    _fighters.Remove(first);
                }
                first = next;
            }
        }

        public void AddAllFromQueue<U>(TurnQueue<U> other) where U : T
        {
            while (!other.IsEmpty())
            {
                var fighter = other.PopUnique();
                if (fighter is not null)
                {
                    Add(fighter);
                }
            }
        }
    }
}