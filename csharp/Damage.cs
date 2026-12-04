using System;

namespace RpgBattleSystem
{
    public readonly struct Damage : IEquatable<Damage>, IComparable<Damage>
    {
        public int Amount { get; }
        public DamageType Type { get; }

        public Damage() : this(0, DamageType.Physical)
        {}

        public Damage(int amount, DamageType type)
        {
            if (amount < 0)
            {
                throw new ArgumentException("Количество урона не может быть отрицательным");
            } 
            Amount = amount;
            Type = type;
        }

        public static Damage operator +(Damage left, Damage right)
        {
            if (left.Type != right.Type)
            {
                throw new InvalidOperationException("Нельзя складывать урон разных типов");
            }  
            return new Damage(left.Amount + right.Amount, left.Type);
        }

        public static Damage operator *(Damage damage, double multiplier)
        {
            if (multiplier < 0.0)
            {
                throw new ArgumentException("Множитель урона не может быть отрицательным");
            } 
            return new Damage((int)Math.Round(damage.Amount * multiplier), damage.Type);
        }

        public static Damage operator *(double multiplier, Damage damage) => damage * multiplier;
        
        public static bool operator ==(Damage left, Damage right) => left.Equals(right);
        public static bool operator !=(Damage left, Damage right) => !left.Equals(right);

        public bool Equals(Damage other) => Amount == other.Amount && Type == other.Type;
        public override bool Equals(object? obj) => obj is Damage other && Equals(other);
        public override int GetHashCode() => HashCode.Combine(Amount, Type);

        public int CompareTo(Damage other)
        {
            int cmp = Amount.CompareTo(other.Amount);
            return cmp != 0 ? cmp : Type.CompareTo(other.Type);
        }
        
        public override string ToString()
        {
            string typeName = Type == DamageType.Physical ? "физический" : "магический";
            return $"{Amount} ({typeName})";
        }
    }
}