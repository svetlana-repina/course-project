using System;
using System.Collections.Generic;
using System.Linq;

namespace RpgBattleSystem
{
    public class TurnQueue<T> where T : BaseCharacter
    {
        private readonly List<T> _fighters = new();

        public void Add(T fighter)
        {
            if (fighter is null)
            {
                return;
            }
            _fighters.Add(fighter);
            _fighters.Sort((a, b) => b.Agility.CompareTo(a.Agility));
        }

        public bool IsEmpty() => _fighters.Count == 0;
        public int Size() => _fighters.Count;

        public T? PeekNext() => _fighters.Count == 0 ? null : _fighters[0];

        public T? PopNext()
        {
            if (_fighters.Count == 0)
            {
                return null;
            }
            var next = _fighters[0];
            _fighters.RemoveAt(0);
            _fighters.Add(next);
            return next;
        }

        public T? PopUnique()
        {
            if (_fighters.Count == 0)
            {
                return null;
            }
            var next = _fighters[0];
            _fighters.RemoveAt(0);
            return next;
        }

        public void RemoveDead()
        {
            _fighters.RemoveAll(f => f is null || !f.IsAlive());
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