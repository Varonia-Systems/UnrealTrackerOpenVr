#include "VaroniaOpenVrBPLibrary.h"

UVaroniaOpenVrBPLibrary::UVaroniaOpenVrBPLibrary(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
}

bool UVaroniaOpenVrBPLibrary::InitVaroniaVR()
{
    if (vr::VRSystem()) return true;
    vr::EVRInitError Error = vr::VRInitError_None;
    vr::VR_Init(&Error, vr::VRApplication_Background);
    return (Error == vr::VRInitError_None);
}

void UVaroniaOpenVrBPLibrary::ShutdownVaroniaVR()
{
    if (vr::VRSystem()) vr::VR_Shutdown();
}

bool UVaroniaOpenVrBPLibrary::GetRawDevicePose(int32 DeviceIndex, bool bWorldSpace, FTransform ParentTransform, FVector& OutLocation, FRotator& OutRotation)
{
    vr::IVRSystem* VRSystem = vr::VRSystem();
    if (!VRSystem) { if (!InitVaroniaVR()) return false; VRSystem = vr::VRSystem(); }
    if (!VRSystem || DeviceIndex < 0 || DeviceIndex >= vr::k_unMaxTrackedDeviceCount) return false;

    vr::TrackedDevicePose_t Poses[vr::k_unMaxTrackedDeviceCount];
    VRSystem->GetDeviceToAbsoluteTrackingPose(vr::TrackingUniverseStanding, 0, Poses, vr::k_unMaxTrackedDeviceCount);

    if (Poses[DeviceIndex].bPoseIsValid)
    {
        const vr::HmdMatrix34_t& m = Poses[DeviceIndex].mDeviceToAbsoluteTracking;

        // --- 1. COORDINATES CONVERSION (OpenVR -> Unreal Local) ---
        FVector RawLocalPos;
        RawLocalPos.X = -m.m[2][3] * 100.f;
        RawLocalPos.Y = m.m[0][3] * 100.f;
        RawLocalPos.Z = m.m[1][3] * 100.f;

        // Extraction des axes pour la rotation
        FVector Forward = FVector(-m.m[2][0], m.m[0][0], m.m[1][0]);
        FVector Right = FVector(-m.m[2][1], m.m[0][1], m.m[1][1]);
        FVector Up = FVector(-m.m[2][2], m.m[0][2], m.m[1][2]);

        // Ta correction d'axe Y inversé
        Right *= -1.0f;

        FMatrix RotationMatrix;
        RotationMatrix.SetAxes(&Forward, &Right, &Up);
        FRotator RawLocalRot = RotationMatrix.Rotator();

        // --- 2. PARENTING LOGIC ---
        if (bWorldSpace)
        {
            // Retourne la position brute dans l'espace de tracking (relatif au 0,0,0 du monde)
            OutLocation = RawLocalPos;
            OutRotation = RawLocalRot;
        }
        else
        {
            // On crée un transform local à partir des datas OpenVR
            FTransform TrackerRelativeTransform(RawLocalRot, RawLocalPos);

            // On l'applique par rapport au Parent (ex: ton Pawn Transform)
            // L'ordre est crucial : Tracker * Parent
            FTransform FinalWorldTransform = TrackerRelativeTransform * ParentTransform;

            OutLocation = FinalWorldTransform.GetLocation();
            OutRotation = FinalWorldTransform.Rotator();
        }

        return true;
    }
    return false;
}

FString UVaroniaOpenVrBPLibrary::GetVRDeviceSerial(int32 DeviceIndex)
{
    vr::IVRSystem* VRSystem = vr::VRSystem();
    if (!VRSystem) return FString("NO_VR_SYSTEM");
    vr::ETrackedPropertyError Error = vr::TrackedProp_Success;
    char Buffer[vr::k_unMaxPropertyStringSize];
    uint32_t Len = VRSystem->GetStringTrackedDeviceProperty(DeviceIndex, vr::Prop_SerialNumber_String, Buffer, sizeof(Buffer), &Error);
    if (Error == vr::TrackedProp_Success) return FString(UTF8_TO_TCHAR(Buffer));
    return FString("UNKNOWN");
}