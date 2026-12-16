//! One outside lamp: the light it throws and the glowing bulb that is seen of it
class ISA_VC_Lamp
{
	LightEntity m_Light;
	ParticleEffectEntity m_Bulb;
	protected int m_iLit = -1;

	void Burn(bool lit)
	{
		int now = lit;
		if (now == m_iLit)
			return;
		if (m_Light && m_Light.IsEnabled() != lit)
			m_Light.SetEnabled(lit);
		// the bulb's particles may not be there yet in the first frame: then it is tried again
		if (m_Bulb && !m_Bulb.GetParticles())
			return;
		m_iLit = now;
		if (m_Bulb)
			m_Bulb.GetParticles().MultParam(-1, EmitterParam.BIRTH_RATE, now);
	}

	void Remove()
	{
		if (m_Light)
			SCR_EntityHelper.DeleteEntityAndChildren(m_Light);
		if (m_Bulb)
			SCR_EntityHelper.DeleteEntityAndChildren(m_Bulb);
		m_Light = null;
		m_Bulb = null;
	}
}
