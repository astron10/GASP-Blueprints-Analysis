#include "Misc/AutomationTest.h"
#include "Animation/HyperMotionMatchingAnimInstance.h"
#include "Animation/AnimSequence.h"
#include "GameFramework/Actor.h"
#include "Components/SkeletalMeshComponent.h"

#if WITH_DEV_AUTOMATION_TESTS

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHyperIsAnimationAlmostCompleteC1Test, "HyperAnimation.Phase3H5A1C1.IsAnimationAlmostCompleteContract", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FHyperIsAnimationAlmostCompleteC1Test::RunTest(const FString& Parameters)
{
	UAnimSequence* Seq = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/Characters/UEFN_Mannequin/Animations/Idle/M_Neutral_Stand_Idle_Loop.M_Neutral_Stand_Idle_Loop"));
	TestNotNull(TEXT("load official UEFN idle sequence"), Seq);
	if (!Seq) { return false; }
	const float Len = Seq->GetPlayLength();
	TestTrue(TEXT("sequence has sufficient play length"), Len > 2.0f);
	UHyperMotionMatchingAnimInstance* Anim = NewObject<UHyperMotionMatchingAnimInstance>(NewObject<USkeletalMeshComponent>(NewObject<AActor>(GetTransientPackage())));
	Anim->CurrentSelectedAnimation = Seq;
	Seq->bLoop = false;
	Anim->CurrentSelectedTime = 0.0f;
	TestFalse(TEXT("non-loop remaining > 0.75 is false"), Anim->IsAnimationAlmostComplete());
	Anim->CurrentSelectedTime = FMath::Max(0.f, Len - 1.5f);
	TestFalse(TEXT("non-loop remaining 1.5 > 0.75 is false"), Anim->IsAnimationAlmostComplete());
	Anim->CurrentSelectedTime = Len - 0.75f;
	TestTrue(TEXT("non-loop remaining exactly 0.75 is true"), Anim->IsAnimationAlmostComplete());
	Anim->CurrentSelectedTime = Len - 0.25f;
	TestTrue(TEXT("non-loop remaining 0.25 <= 0.75 is true"), Anim->IsAnimationAlmostComplete());
	Anim->CurrentSelectedTime = Len;
	TestTrue(TEXT("non-loop at end remaining 0 is true"), Anim->IsAnimationAlmostComplete());
	Anim->CurrentSelectedTime = Len - 0.75f;
	Seq->bLoop = true;
	TestFalse(TEXT("looping animation is never almost complete"), Anim->IsAnimationAlmostComplete());
	Seq->bLoop = false;
	Anim->CurrentSelectedAnimation = nullptr;
	TestFalse(TEXT("null animation returns false"), Anim->IsAnimationAlmostComplete());
	Anim->CurrentSelectedAnimation = Seq;
	Anim->CurrentSelectedTime = -1.f;
	TestFalse(TEXT("negative time invalid returns false"), Anim->IsAnimationAlmostComplete());
	Anim->CurrentSelectedTime = Len + 1.f;
	TestFalse(TEXT("time past length invalid returns false"), Anim->IsAnimationAlmostComplete());
	return true;
}

#endif


