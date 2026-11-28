#include "logger.h"
#include "util.h"
#include <iostream>
#include <fstream>

using namespace std;

// File persistence for savegame.txt and game_summary.txt using primitive variables

bool saveGameStateToFile(const char* filename,
                         int playerFloor, int playerRoom,
                         int energy, int time, int score,
                         const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                         const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
                         const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                         const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]);

bool loadGameStateFromFile(const char* filename,
                           int& playerFloor, int& playerRoom,
                           int& energy, int& time, int& score,
                           char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                           bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                           char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                           int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]);

void writeGameSummaryReport(const char* filename,
                            int score, int remainingEnergy, int remainingTime,
                            const bool objectives[NUM_OBJECTIVES], bool victory){
                                ofstream fout(filename);
                                if(!fout.is_open()){
                                    return;
                                }

                                fout<<"==========GAME SUMMARY=========="<<endl;
                                fout<<"Game Status: ";
                                if(victory){
                                    fout<<"MISSION VICTORY"<<endl;
                                }
                                else{
                                    fout<<"MISSION FAILED"<<endl;
                                }

                                fout<<"FINAL SCORE: "<<score<<endl;

                                fout<<"Remaining Energy: "<<remainingEnergy<<endl;
                                fout<<"Remaining Time: "<<remainingTime<<endl;
                                
                                const char* text[NUM_OBJECTIVES] = {"Master Key Collected?", "Clue 4 Found?",
                                                                    "Clue 2 Found?", "Clue 7 Found?",
                                                                    "Cabinet Unlocked?", "Train Key Found?",
                                                                    "Fuse Collected?", "Fuse Installed?" ,
                                                                    "Lift Pass Found?", "Lift 2 Active?",
                                                                    "Passenger Rescued?", "Cat Carrier Collected?", 
                                                                    "Cat Secured?", "Train Prepared?", 
                                                                    "Mission Won?", "Mission Failed?"};
                                
                                for(int i=0; i<=NUM_OBJECTIVES-1; i++){
                                    if(objectives[i] == 1){
                                        fout<<text[i]<<"......Yes"<<endl;
                                    }
                                    else{
                                        fout<<text[i]<<"......No"<<endl;
                                    }
                                }

                                fout.close();


                            }
