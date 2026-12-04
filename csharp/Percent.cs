using System;
using System.Numerics;

namespace RpgBattleSystem
{
    static class MathHelper
    {
        public static double Percent<T>(T part, T whole) where T : INumber<T>
        {
            if (whole == T.Zero)
            {
                throw new ArgumentException("Целое не может быть 0");
            }
            return (double.CreateChecked(part) / double.CreateChecked(whole)) * 100.0;
        }
    }
}