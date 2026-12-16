//! Standard three-position supply. Each vehicle maps its controls and decides when its source is ready.
class ISA_VC_Power
{
	static const int OFF = 0;
	static const int BATTERY = 1;
	static const int MAIN = 2;

	static void Resolve(int selection, bool sourceReady, out bool battery, out bool main)
	{
		battery = selection > OFF;
		main = selection == MAIN && sourceReady;
	}
}

//! Values may be fractions or vehicle-specific units. Keep the same units for current and loss.
class ISA_VC_Condition
{
	static float Remaining(float current, float loss)
	{
		return Math.Max(current - loss, 0);
	}

	//! Warning and critical thresholds are fractions of the original capacity.
	static int Stage(float current, float capacity, float warning, float critical)
	{
		if (current < capacity * critical)
			return 2;
		if (current < capacity * warning)
			return 1;
		return 0;
	}
}
