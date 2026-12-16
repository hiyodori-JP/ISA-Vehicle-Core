//! Calm datum for instruments and instantaneous height for floating objects.
class ISA_VC_Environment
{
	static float SeaLevel(BaseWorld world)
	{
		if (world && world.IsOcean())
			return world.GetOceanBaseHeight();
		return 0;
	}

	static float WaterAt(BaseWorld world, vector at)
	{
		if (world && world.IsOcean())
			return world.GetOceanHeight(at[0], at[2]);
		return 0;
	}

	static float Rain(BaseWorld source)
	{
		ChimeraWorld world = ChimeraWorld.CastFrom(source);
		if (!world)
			return 0;
		TimeAndWeatherManagerEntity weather = world.GetTimeAndWeatherManager();
		if (!weather)
			return 0;
		return weather.GetRainIntensity();
	}
}
