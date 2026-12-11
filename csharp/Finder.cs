using System.Collections.Generic;

namespace RpgBattleSystem
{
    public static class Finder
    {
        public static BaseCharacter? Find(IReadOnlyList<BaseCharacter> fighters, string name)
        {
            foreach (var c in fighters)
            {
                if (c.Name == name)
                {
                    return c;
                }
            }
            return null;
        }

        public static BaseCharacter? Find(IReadOnlyList<BaseCharacter> fighters, int index)
        {
            if (index < 0 || index >= fighters.Count)
            {
                return null;
            }
            return fighters[index];
        }
    }
}