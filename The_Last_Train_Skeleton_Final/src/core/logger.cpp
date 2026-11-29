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
                         const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){

                            ofstream fout(filename);
                            if(!fout.is_open()){
                                return false;
                            }
                            
                            //Player location
                            fout << playerFloor << " " << playerRoom << endl;

                            //numbers that will change while playing
                            fout << energy << " " << time << " " << score << endl;

                            //emergency trips left
                            fout << emergencyTripsLeft << endl;


                            fout << inventoryCount;
                            for(int i = 0; i < inventoryCount; i++){
                                fout << " " << inventory[i];
                            }
                            fout << endl;

                            //16 objective flags
                            for(int i = 0; i < NUM_OBJECTIVES; i++){
                                fout << objectives[i] << " ";
                            }
                            fout << endl;


                            for(int f = 0; f < NUM_FLOORS; f++){
                                for(int r = 0; r < ROOMS_PER_FLOOR; r++){
                                    int count = entityCounts[f][r];
                                    if(count > MAX_ENTITIES_PER_ROOM){
                                        count = MAX_ENTITIES_PER_ROOM;
                                    }
                                    fout << count;
                                    for(int k = 0; k < count; k++){
                                        fout << " " << roomEntities[f][r][k];

                                    }
                                    fout << endl;

                                }
                            }

                            bool allOk = !fout.fail();
                            fout.close();
                            return allOk;

                         }

bool loadGameStateFromFile(const char* filename,
                           int& playerFloor, int& playerRoom,
                           int& energy, int& time, int& score,
                           char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                           bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                           char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                           int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){

                            ifstream fin(filename);
                            if(!fin.is_open()){
                                return false;
                            }

                            fin >> playerFloor >> playerRoom;
                            fin >> energy >> time >> score;
                            fin >> emergencyTripsLeft;

                            fin >> inventoryCount;
                            if(inventoryCount < 0 || inventoryCount > MAX_INVENTORY_CAPACITY){
                                return false;
                            }

                            for(int i = 0; i < inventoryCount; i++){
                                fin >> inventory[i];
                            }

                            for(int i = 0; i < NUM_OBJECTIVES; i++){
                                int flag;
                                fin >> flag;
                                objectives[i] = (flag != 0);
                            }

                            for(int f = 0; f < NUM_FLOORS; f++){
                                for(int r = 0; r < ROOMS_PER_FLOOR; r++){
                                    fin >> entityCounts[f][r];
                                    if(entityCounts[f][r] < 0 || entityCounts[f][r] > MAX_ENTITIES_PER_ROOM){
                                        return false;
                                    }
                                    for(int k = 0; k < entityCounts[f][r]; k++){
                                        fin >> roomEntities[f][r][k];
                                    }
                                }
                            }

                            if(fin.fail()){
                                return false;
                            }

                            fin.close();
                            return true;

                                                                                
                        }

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
                                    fout<<"Result: VICTORY"<<endl;
                                }
                                else{
                                    fout<<"Result: DEFEAT"<<endl;
                                }

                                fout<<"FINAL SCORE: "<<score<<endl;

                                fout<<"Remaining Energy: "<<remainingEnergy<<endl;
                                fout<<"Remaining Time: "<<remainingTime<<endl;
                                
                                const char* label[NUM_OBJECTIVES] = { "Master Key collected", "Clue digit 4 found", "Clue digit 2 found",
                                                                      "Clue digit 7 found", "Cabinet unlocked", "Train Key collected",
                                                                    "Fuse collected", "Fuse installed", "Lift Pass collected",
                                                                    "Lift 2 active", "Passenger rescued", "Cat Carrier collected",
                                                                    "Cat secured", "Train prepared", "Mission won", "Mission failed"};
                                fout << "Objectives:" << endl;
                                for(int i=0; i<=NUM_OBJECTIVES-1; i++){
                                    if(objectives[i] == 1){
                                        fout<<label[i]<<"......Yes"<<endl;
                                    }
                                    else{
                                        fout<<label[i]<<"......No"<<endl;
                                    }
                                }

                                fout.close();


                            }
