#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include "config.h"
#include <iostream>
using namespace std;

// Modular simulation loop using primitive variables


void runSimulation(int& playerFloor, int& playerRoom,
                   int& energy, int& time, int& score,
                   char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                   bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                   char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                   char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                   int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]);

bool handleMoveCommand(int targetFloor, int targetRoom,
                       int& currentFloor, int& currentRoom,
                       int& energy, int& time,
                       const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                       const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                       int& emergencyTripsLeft, bool lift2Operational){

                        if(targetRoom<1 || targetRoom>ROOMS_PER_FLOOR || targetFloor<1 || targetFloor>NUM_FLOORS){
                            cout<<"INVALID ROOM!!"<<endl;
                            return false;
                        }

                        if (targetFloor == currentFloor && targetRoom == currentRoom){
                            cout<<"Same Room!!"<<endl;
                            return false;
                        }
                        char connType = CONN_NONE;
                        if(!isDirectlyConnected(currentFloor, currentRoom, targetFloor, targetRoom, horizontalConn,connType)){
                            cout<<"No direct Connection to the room!"<<endl;
                            return false;
                        }

                        if(!canTraverse(targetFloor, targetRoom, connType, inventory,
                                    inventoryCount, emergencyTripsLeft, lift2Operational)){
                                        if(connType==CONN_LOCKED_DOOR){
                                            cout<<"The Player Must have a master key to Unlock Locked door!"<<endl;
                                        }
                                        else if(connType == CONN_SOLID_WALL){
                                            cout<<"Solid Wall, Can't Cross"<<endl;
                                        }
                                        else if(connType == CONN_LIFT2){
                                            cout<<"Lift 2 out of Order, Install Fuse and get the lift pass, or use emergency trip"<<endl;
                                        }
                                        return false;
                                    }
                        
                        int dEnergy = 0, dTime = 0;
                        
                        if(connType == CONN_WINDOW){
                            dEnergy = COST_MOVE_WINDOW_ENERGY;
                            dTime = COST_MOVE_WINDOW_TIME;
                        }
                        else if(connType == CONN_LIFT1|| connType == CONN_LIFT2){
                            dEnergy = COST_MOVE_LIFT_ENERGY;
                            dTime = COST_MOVE_LIFT_TIME;
                        }
                        else {
                            dEnergy = COST_MOVE_ORDINARY_ENERGY;
                            dTime = COST_MOVE_ORDINARY_TIME;
                        }

                        applyResourceDelta(energy, time, dEnergy, dTime);
                        currentRoom = targetRoom;
                        currentFloor = targetFloor;

                        if(connType == CONN_LIFT2 && (!lift2Operational)){
                            emergencyTripsLeft--;
                            cout<<"Emergency trip Used...Remaining Emergency Trips: "<<emergencyTripsLeft<<endl;
                            return true;
                        }
                        return true;
                       }

bool handleInspectCommand(int currentFloor, int currentRoom,
                          int& energy, int& time,
                          const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int entityCount,
                          bool objectives[NUM_OBJECTIVES], int& score);

bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
                          int& energy, int& time, int& score,
                          char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int& entityCount,
                          char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                          bool objectives[NUM_OBJECTIVES]);

bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES]);

bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
                                bool objectives[NUM_OBJECTIVES], int& score,
                                char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                                int& entityCount);

bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES]){
    if(objectives[OBJ_MISSION_WON]){
        return true;
    }
    else if(energy<=0 || time<=0){
        return true;
    }
    return false;
}
