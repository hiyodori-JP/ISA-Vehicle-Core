//! Fires once when a key goes down, then repeatedly while it stays down
class ISA_VC_KeyRepeat
{
	protected float m_fDelay;      // [s] held this long before it starts repeating
	protected float m_fInterval;   // [s] between repeats
	protected int m_iSide;
	protected float m_fWait;

	void ISA_VC_KeyRepeat(float delay = 0.4, float interval = 0.2)
	{
		m_fDelay = delay;
		m_fInterval = interval;
	}

	//! side is -1, 0 or 1 for the keys held now. Returns the side to act on this frame, else 0.
	int Step(int side, float dt)
	{
		if (side != m_iSide)
		{
			m_iSide = side;
			m_fWait = m_fDelay;
			return side;
		}
		if (side == 0)
			return 0;
		m_fWait -= dt;
		if (m_fWait > 0)
			return 0;
		m_fWait = m_fInterval;
		return side;
	}
}

//! Use the projections that were drawn. Each vector contains pixel x, y and radius.
//! A non-positive radius marks a hidden control. Overlaps prefer the closest relative centre.
class ISA_VC_Input
{
	static int Pick(array<vector> projected, float x, float y)
	{
		int best = -1;
		float nearest = 1;
		for (int i = 0; i < projected.Count(); i++)
		{
			vector at = projected[i];
			if (at[2] <= 0)
				continue;
			float dx = at[0] - x;
			float dy = at[1] - y;
			float part = (dx * dx + dy * dy) / (at[2] * at[2]);
			if (part >= nearest)
				continue;
			nearest = part;
			best = i;
		}
		return best;
	}
}
