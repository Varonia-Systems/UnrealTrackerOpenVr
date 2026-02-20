#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "openvr.h" 
#include "VaroniaOpenVrBPLibrary.generated.h"

UCLASS()
class UVaroniaOpenVrBPLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_UCLASS_BODY()

    UFUNCTION(BlueprintCallable, Category = "Varonia|OpenVR")
    static bool InitVaroniaVR();

    /** * Récupère la pose du tracker.
     * bWorldSpace : Si vrai, renvoie les coordonnées relatives à l'origine du monde Unreal.
     * ParentTransform : Si bWorldSpace est faux, utilise cette transformation comme base (ex: la position de ton VRRoot).
     */
    UFUNCTION(BlueprintCallable, Category = "Varonia|OpenVR")
    static bool GetRawDevicePose(int32 DeviceIndex, bool bWorldSpace, FTransform ParentTransform, FVector& OutLocation, FRotator& OutRotation);

    UFUNCTION(BlueprintCallable, Category = "Varonia|OpenVR")
    static FString GetVRDeviceSerial(int32 DeviceIndex);

    UFUNCTION(BlueprintCallable, Category = "Varonia|OpenVR")
    static void ShutdownVaroniaVR();
};