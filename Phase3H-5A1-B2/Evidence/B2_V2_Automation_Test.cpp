#include "Misc/AutomationTest.h"
#include "Animation/HyperMotionMatchingAnimInstance.h"

#if WITH_DEV_AUTOMATION_TESTS

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHyperLocomotionSetupB2V2Test, "HyperAnimation.Phase3H5A1B2.LocomotionSetupNativeContract", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FHyperLocomotionSetupB2V2Test::RunTest(const FString& Parameters)
{
	EHyperGASPLocomotionSetup Out = EHyperGASPLocomotionSetup::StateMachine;

	Out = EHyperGASPLocomotionSetup::StateMachine;
	bool bResult = UHyperMotionMatchingAnimInstance::TryGetLocomotionSetupBranch(0, Out);
	TestTrue(TEXT("input 0 returns true"), bResult);
	TestTrue(TEXT("input 0 outputs MotionMatching"), Out == EHyperGASPLocomotionSetup::MotionMatching);

	Out = EHyperGASPLocomotionSetup::MotionMatching;
	bResult = UHyperMotionMatchingAnimInstance::TryGetLocomotionSetupBranch(1, Out);
	TestTrue(TEXT("input 1 returns true"), bResult);
	TestTrue(TEXT("input 1 outputs StateMachine"), Out == EHyperGASPLocomotionSetup::StateMachine);

	const int32 InvalidInputs[] = {2, -1, 99};
	for (const int32 Input : InvalidInputs)
	{
		Out = EHyperGASPLocomotionSetup::StateMachine;
		bResult = UHyperMotionMatchingAnimInstance::TryGetLocomotionSetupBranch(Input, Out);
		TestFalse(FString::Printf(TEXT("input %d returns false"), Input), bResult);
		TestTrue(FString::Printf(TEXT("input %d leaves Out sentinel StateMachine unchanged"), Input), Out == EHyperGASPLocomotionSetup::StateMachine);
	}
	return true;
}

#endif
