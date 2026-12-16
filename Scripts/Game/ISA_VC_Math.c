//! Coordinates in metres, angles in degrees, time in seconds.
class ISA_VC_Math
{
	static vector Cross(vector a, vector b)
	{
		return Vector(a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]);
	}

	static float Share(float value, float from, float to)
	{
		if (to <= from)
		{
			if (value < from)
				return 0;
			return 1;
		}
		return Math.Clamp((value - from) / (to - from), 0, 1);
	}

	static float Approach(float value, float target, float step)
	{
		return value + Math.Clamp(target - value, -step, step);
	}

	static float Lag(float value, float target, float time, float dt)
	{
		if (time <= 0)
			return target;
		return value + (target - value) * Math.Clamp(dt / time, 0, 1);
	}

	static float Wrap360(float deg)
	{
		while (deg < 0)
			deg += 360;
		while (deg >= 360)
			deg -= 360;
		return deg;
	}

	static float Wrap180(float deg)
	{
		deg = Wrap360(deg);
		if (deg > 180)
			deg -= 360;
		return deg;
	}

	//! North (+Z) is zero, east (+X) is 90.
	static float Heading(vector forward)
	{
		return Wrap360(Math.Atan2(forward[0], forward[2]) * Math.RAD2DEG);
	}

	static vector Rotate(vector point, vector unitAxis, float cosine, float sine)
	{
		return point * cosine + Cross(unitAxis, point) * sine + unitAxis * (vector.Dot(unitAxis, point) * (1 - cosine));
	}
}
