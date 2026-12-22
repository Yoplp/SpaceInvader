#include "Engine/SaveSubsystem.h"
#include "Core/SubsystemCollection.h"
#include "raylib.h"
#include <fstream>
#include <iostream>
#include <string>

REGISTER_ENGINE_SUBSYSTEM(SaveSubsystem)

// fichier de sauvegarde à côté de l'exécutable
static std::string GetSavePath() {
    return std::string(GetApplicationDirectory()) + "save.txt";
}

void SaveSubsystem::Initialize(SubsystemCollection& collection) {
    std::ifstream file(GetSavePath());  //ouvre le flux 
    if (file >> m_bestScore) {           
        std::cout << "[Save] Meilleur score charge : " << m_bestScore << std::endl;
    } else {
        m_bestScore = 0;                 // premier lancement où score nullos
        std::cout << "[Save] Aucune sauvegarde, meilleur score = 0" << std::endl;
    }
}   

void SaveSubsystem::Deinitialize() {
    std::ofstream file(GetSavePath());  //écrase l'ancien txt
    file << m_bestScore;
    std::cout << "[Save] Meilleur score ecrit : " << m_bestScore << std::endl;
}

void SaveSubsystem::SubmitScore(int score) {
    if (score > m_bestScore) {
        m_bestScore = score;
    }
}
