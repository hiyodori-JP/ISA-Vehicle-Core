//! Sound inputs are registered in the order used by the addon sound bank.
//! Only the values change after registration. Replay them in UpdateSoundJob.
class ISA_VC_SoundSignals
{
	protected ref array<string> m_aNames = {};
	protected ref array<float> m_aValues = {};

	void Add(string name, float initial)
	{
		m_aNames.Insert(name);
		m_aValues.Insert(initial);
	}

	string Name(int index)
	{
		return m_aNames[index];
	}

	void Set(int index, float value)
	{
		m_aValues[index] = value;
	}

	void Apply(SoundComponent speaker)
	{
		for (int i = 0; i < m_aNames.Count(); i++)
			speaker.SetSignalValueStr(m_aNames[i], m_aValues[i]);
	}
}

class ISA_VC_Audio
{
	static bool Playing(SoundComponent speaker, AudioHandle sound)
	{
		return speaker && sound != AudioHandle.Invalid && !speaker.IsFinishedPlaying(sound);
	}

	static AudioHandle Stop(SoundComponent speaker, AudioHandle sound)
	{
		if (speaker && sound != AudioHandle.Invalid)
			speaker.Terminate(sound);
		return AudioHandle.Invalid;
	}
}
