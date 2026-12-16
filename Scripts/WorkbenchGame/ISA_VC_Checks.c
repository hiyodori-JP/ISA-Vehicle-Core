[WorkbenchPluginAttribute(name: "ISA Vehicle Core local checks", wbModules: {"ResourceManager"}, awesomeFontCode: 0xf021)]
class ISA_VC_Checks : WorkbenchPlugin
{
	int checks;
	int failed;

	void Check(bool passed, string label)
	{
		checks++;
		if (!passed)
		{
			failed++;
			PrintFormat("VC_TEST FAIL %1", label);
		}
	}

	override void RunCommandline()
	{
		Run();
	}

	override void Run()
	{
		checks = 0;
		failed = 0;
		Check(ISA_VC_SeatRules.Get() != null && !ISA_VC_SeatRules.Get().Direct(null), "no vehicle");
		Check(!ISA_VC_Crew.Available(null, null) && !ISA_VC_Crew.IsAboard(null, null), "no crew");
		Check(ISA_VC_Crew.Occupant(null, "Pilot") == null, "no manager");
		Check(ISA_VC_Math.Wrap360(-721) == 359 && ISA_VC_Math.Wrap180(181) == -179, "wrap");
		Check(ISA_VC_Math.Heading("1 0 0") == 90 && ISA_VC_Math.Wrap360(-90) == 270, "heading");
		Check(ISA_VC_Math.Share(2, 2, 2) == 1 && ISA_VC_Math.Share(1, 2, 2) == 0, "step");
		Check(ISA_VC_Math.Approach(1, 4, 0.5) == 1.5 && ISA_VC_Math.Lag(1, 4, 0, 0) == 4, "motion");
		Check(ISA_VC_Motion.Angle(359, 1, 0.5) == 360, "heading across north");
		Check(ISA_VC_Motion.Blend("0 0 0", "21 0 0", 0.01, 20) == 1, "snap");
		Check(ISA_VC_Motion.Blend("0 0 0", "21 0 0", 0.0625, 50) == 0.5, "blend");
		Check(ISA_VC_Motion.Predict("1 2 3", "2 4 6", 0.5) == "2 4 6", "predict");
		Check(ISA_VC_Math.Rotate("1 0 0", "0 1 0", 0, 1) == "0 0 -1", "rotation");
		float elapsed;
		Check(!ISA_VC_Motion.Due(elapsed, 0.025, 0.05, true), "delayed first");
		Check(ISA_VC_Motion.Due(elapsed, 0.025, 0.05, true) && elapsed == 0, "send");
		Check(!ISA_VC_Motion.Due(elapsed, 2, 0.05, false) && ISA_VC_Motion.Due(elapsed, 0, 0.05, true), "resume");
		array<vector> projected = {"0 0 0", "10 20 5", "14 22 10"};
		Check(ISA_VC_Input.Pick(projected, 11, 20) == 1 && ISA_VC_Input.Pick(projected, 40, 50) == -1, "pointer");
		ISA_VC_KeyRepeat repeatKey = new ISA_VC_KeyRepeat(0.25, 0.1);
		Check(repeatKey.Step(1, 0) == 1 && repeatKey.Step(1, 0.1) == 0 && repeatKey.Step(1, 0.16) == 1 && repeatKey.Step(-1, 0) == -1, "repeat");
		Check(ISA_VC_Environment.SeaLevel(null) == 0 && ISA_VC_Environment.WaterAt(null, vector.Zero) == 0, "no ocean");
		ISA_VC_SoundSignals bank = new ISA_VC_SoundSignals();
		bank.Add("gain", 0);
		bank.Add("pitch", 1);
		bank.Set(1, 1.1);
		Check(bank.Name(1) == "pitch" && !ISA_VC_Audio.Playing(null, AudioHandle.Invalid), "sound bank");
		bool battery, main;
		ISA_VC_Power.Resolve(ISA_VC_Power.OFF, true, battery, main);
		Check(!battery && !main, "supply off");
		ISA_VC_Power.Resolve(ISA_VC_Power.BATTERY, true, battery, main);
		Check(battery && !main, "battery only");
		ISA_VC_Power.Resolve(ISA_VC_Power.MAIN, false, battery, main);
		Check(battery && !main, "source unavailable");
		ISA_VC_Power.Resolve(ISA_VC_Power.MAIN, true, battery, main);
		Check(battery && main, "main available");
		Check(ISA_VC_Condition.Remaining(1, 2) == 0 && ISA_VC_Condition.Remaining(5, 2) == 3, "condition");
		Check(ISA_VC_Condition.Stage(50, 100, 0.5, 0.25) == 0 && ISA_VC_Condition.Stage(25, 100, 0.5, 0.25) == 1 && ISA_VC_Condition.Stage(24, 100, 0.5, 0.25) == 2, "thresholds");
		PrintFormat("VC_TEST checks=%1 failed=%2", checks, failed);
	}
}
