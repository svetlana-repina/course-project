namespace RpgBattleSystem
{
    public enum CharacterClass
    {
        Warrior,
        Mage,
        Priest,
        Rogue
    }

    public static class CharacterClassExtensions
    {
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