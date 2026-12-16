//! Shared timing and pose operations. Addons retain authority, RPC formats and orientation conventions.
class ISA_VC_Motion
{
	//! Initialise elapsed to interval for an immediate first send, or zero to wait one interval.
	static bool Due(inout float elapsed, float dt, float interval, bool enabled)
	{
		elapsed += dt;
		if (elapsed < interval)
			return false;
		if (!enabled)
		{
			elapsed = interval;
			return false;
		}
		elapsed = 0;
		return true;
	}

	static vector Predict(vector position, vector velocity, float age)
	{
		return position + velocity * age;
	}

	static float Blend(vector current, vector target, float dt, float snapDistance, float rate = 8)
	{
		if (vector.DistanceSq(current, target) > snapDistance * snapDistance)
			return 1;
		return Math.Clamp(dt * rate, 0, 1);
	}

	static float Angle(float current, float target, float blend)
	{
		return current + ISA_VC_Math.Wrap180(target - current) * blend;
	}

	static void SetLocal(IEntity entity, vector pose[4])
	{
		if (!entity)
			return;
		entity.SetLocalTransform(pose);
		entity.Update();
	}

	static void Place(IEntity entity, vector at, vector angles)
	{
		vector pose[4];
		Math3D.AnglesToMatrix(angles, pose);
		pose[3] = at;
		SetLocal(entity, pose);
	}
}
