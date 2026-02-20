using System.IO;
using UnrealBuildTool;

public class VaroniaOpenVr : ModuleRules
{
    public VaroniaOpenVr(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

        // Dépendances de base
        PublicDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore"
        });

        // --- CORRECTION : AJOUT DES MODULES EDITEUR ---
        if (Target.bBuildEditor)
        {
            PrivateDependencyModuleNames.AddRange(new string[] {
                "UnrealEd",
                "EditorFramework"
            });
        }

        // --- GESTION DES CHEMINS ---
        string ThirdPartyPath = Path.GetFullPath(Path.Combine(ModuleDirectory, "../../ThirdParty/OpenVR"));
        string IncludePath = Path.Combine(ThirdPartyPath, "Include");
        string LibPath = Path.Combine(ThirdPartyPath, "Lib/Win64");

        // Ajout du dossier Include
        PublicIncludePaths.Add(IncludePath);

        // --- LIAISON DU FICHIER .LIB ---
        string LibFile = Path.Combine(LibPath, "openvr_api.lib");
        if (File.Exists(LibFile))
        {
            PublicAdditionalLibraries.Add(LibFile);
        }

        // --- GESTION DE LA DLL POUR LE PACKAGING ---
        string DllName = "openvr_api.dll";
        string DllPath = Path.Combine(LibPath, DllName);

        if (File.Exists(DllPath))
        {
            // 1. Chargement différé
            PublicDelayLoadDLLs.Add(DllName);

            // 2. Copie automatique vers le dossier de build final
            RuntimeDependencies.Add("$(BinaryOutputDir)/" + DllName, DllPath);

            System.Console.WriteLine("VaroniaOpenVR: DLL configurée avec succès : " + DllPath);
        }
        else
        {
            System.Console.WriteLine("VaroniaOpenVR: ERREUR - DLL introuvable ici : " + DllPath);
        }
    }
}