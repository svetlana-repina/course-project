namespace RpgBattleSystem
{
    public enum CharacterClass
    {
        Warrior,
        Mage,
        Priest,
        Rogue
    }

    public readonly record struct ClassBaseStats(
        int Strength,
        int MaxStamina,
        int Agility,
        int Defense,
        int Intelligence,
        double Crit,
        double CritChance
    );

    public static class CharacterClassExtensions
    {
        public static readonly ClassBaseStats[] ClassBaseStatsTable =
        {
            new(10, 50,  5, 10,  3, 1.30,  6.0),
            new( 3, 10, 10,  5, 25, 1.75, 10.0),
            new( 3, 10, 10,  5, 15, 1.50,  8.0),
            new( 5, 65, 20,  5,  3, 1.50, 12.0)
        };

        public static ClassBaseStats GetBaseStats(this CharacterClass c) => ClassBaseStatsTable[(int)c];

        public static string ClassToString(this CharacterClass c) => c switch
        {
            CharacterClass.Warrior => "воин",
            CharacterClass.Mage    => "маг",
            CharacterClass.Priest  => "жрец",
            CharacterClass.Rogue   => "разбойник",
            _                      => "?"
        };
    }
}