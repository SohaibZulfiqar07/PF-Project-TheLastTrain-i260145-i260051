#include <iomanip>
#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include "config.h"
#include "level.h"
#include <iostream>
using namespace std;

// Modular simulation loop using primitive variables


void runSimulation(int& playerFloor, int& playerRoom,
                   int& energy, int& time, int& score,
                   char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                   bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                   char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                   char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                   int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){


                    int attempts = 0;
                    cout << "Choose your starting floor (1-5) and room (1-4): ";
                    while (!(cin >> playerFloor >> playerRoom) ||
                        !validateStartingRoom(playerFloor, playerRoom, horizontalConn)) {
                        attempts++;
                        if (attempts >= 5) {
                            cout << "Too many invalid attempts. Exiting." << endl;
                            return;
                        }
                        cin.clear();
                        cin.ignore(1000, '\n');
                        cout << "Invalid start room, try again: ";
                    }

                    cout << "Commands: move F R | inspect | collect X | use X | unlock CODE | board | save | load | quit" << endl;

                    bool quit = false;


                    while (!quit) {

                        renderDashboard(playerFloor, playerRoom, energy, time, score,
                                        inventory, inventoryCount, emergencyTripsLeft);
                        renderRoomDetails(playerFloor, playerRoom, roomEntities,
                                        entityCounts[playerFloor - 1][playerRoom - 1]);
                        renderAsciiBuilding(playerFloor, playerRoom);
                        renderObjectivesChecklist(objectives);

                        char cmd[MAX_NAME_LEN];
                        cout << "> ";
                        if (!(cin >> setw(MAX_NAME_LEN) >> cmd)) break;

                        if (stringEquals(cmd, "move")) {
                            int tf, tr;
                            if (!(cin >> tf >> tr)) {
                                cin.clear();
                                cin.ignore(1000, '\n');
                                cout << "Use: move FLOOR ROOM" << endl;
                                continue;
                            }
                            bool lift2Operational = objectives[OBJ_FUSE_INSTALLED] && objectives[OBJ_LIFT_PASS];
                            handleMoveCommand(tf, tr, playerFloor, playerRoom, energy, time,
                                            horizontalConn, inventory, inventoryCount,
                                            emergencyTripsLeft, lift2Operational);
                        }
                        else if (stringEquals(cmd, "inspect")) {
                            handleInspectCommand(playerFloor, playerRoom, energy, time, roomEntities,
                                                entityCounts[playerFloor - 1][playerRoom - 1], objectives, score);
                        }
                        else if (stringEquals(cmd, "collect")) {
                            char sym;
                            cin >> sym;
                            bool ok = handleCollectCommand(sym, playerFloor, playerRoom, energy, time, score, roomEntities,
                                                        entityCounts[playerFloor - 1][playerRoom - 1],
                                                        inventory, inventoryCount, objectives);
                            if (ok && sym == ENT_EMERGENCY_CARD) {
                                emergencyTripsLeft = 3;
                                cout << "The card grants you 3 emergency trips on Lift 2." << endl;
                            }
                        }
                        else if (stringEquals(cmd, "use")) {
                            char sym;
                            cin >> sym;
                            handleUseCommand(sym, playerFloor, playerRoom, energy, time, score,
                                            inventory, inventoryCount, objectives);
                        }
                        else if (stringEquals(cmd, "unlock")) {
                            char code[MAX_NAME_LEN];
                            cin >> setw(MAX_NAME_LEN) >> code;
                            bool ok = handleUnlockCabinetCommand(code, playerFloor, playerRoom, objectives, score, roomEntities,
                                                                entityCounts[playerFloor - 1][playerRoom - 1]);
                            if (ok) {
                                applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
                            }
                        }
                        else if (stringEquals(cmd, "board")) {
                            handleUseCommand(ENT_CABINET_TRAIN_KEY, playerFloor, playerRoom, energy, time, score,
                                            inventory, inventoryCount, objectives);
                        }
                        else if (stringEquals(cmd, "save")) {
                            if (saveGameStateToFile("out/savegame.txt", playerFloor, playerRoom, energy, time, score,
                                                    inventory, inventoryCount, objectives, emergencyTripsLeft,
                                                    roomEntities, entityCounts)) {
                                cout << "Game saved." << endl;
                            } else {
                                cout << "Could not save the game." << endl;
                            }
                        }
                        else if (stringEquals(cmd, "load")) {
                            if (loadGameStateFromFile("out/savegame.txt", playerFloor, playerRoom, energy, time, score,
                                                      inventory, inventoryCount, objectives, emergencyTripsLeft,
                                                      roomEntities, entityCounts)) {
                                cout << "Game loaded." << endl;
                            } else {
                                cout << "Could not load the game." << endl;
                            }
                        }
                        else if (stringEquals(cmd, "quit")) {
                            quit = true;
                        }
                        else {
                            cout << "Unknown command." << endl;
                        }

                        if (checkEndConditions(energy, time, objectives)) break;
                    }


                    bool victory = objectives[OBJ_MISSION_WON];
                    if (!victory) {
                        objectives[OBJ_MISSION_FAILED] = true;
                    }
                    writeGameSummaryReport("out/game_summary.txt", score, energy, time, objectives, victory);

                    if (victory) cout << "MISSION VICTORY! Final score: " << score << endl;
                    else         cout << "MISSION FAILED. Final score: " << score << endl;
                }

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
                          bool objectives[NUM_OBJECTIVES], int& score){

                        applyResourceDelta(energy, time, COST_INSPECT_ENERGY, COST_INSPECT_TIME);

                        bool foundSomething = false;


                        for (int i = 0; i < entityCount; i++) {
                            char sym = roomEntities[currentFloor - 1][currentRoom - 1][i];


                            int obj = -1;
                            if (sym == ENT_CLUE_4) 
                                obj = OBJ_CLUE_4;

                            if (sym == ENT_CLUE_2) 
                                obj = OBJ_CLUE_2;

                            if (sym == ENT_CLUE_7)
                                obj = OBJ_CLUE_7;



                            if (obj != -1 && !objectives[obj]) {

                                objectives[obj] = true;


                                applyScoreDelta(score, SCORE_CLUE_FOUND);

                                cout<<"You Found Clue Digit: "<<sym<<endl;
                                foundSomething = true;
                            }
                        }
                        if (!foundSomething) {
                            cout << "You search the room but find nothing new." << endl;
                        }
                        return true;
  
}

bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
                          int& energy, int& time, int& score,
                          char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int& entityCount,
                          char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                          bool objectives[NUM_OBJECTIVES]){

                            int f = currentFloor - 1;
                            int r = currentRoom - 1;


                            int pos = -1;
                            for (int i = 0; i < entityCount; i++) {
                                if (roomEntities[f][r][i] == itemSymbol) { pos = i; break; }
                            }
                            if (pos == -1) {
                                cout << "That item is not here." << endl;
                                return false;
                            }

                            if (itemSymbol == ENT_CAT || itemSymbol == ENT_PASSENGER ||
                                 itemSymbol == ENT_CONTROL_PANEL || itemSymbol == ENT_CABINET_TRAIN_KEY ||
                                 itemSymbol == ENT_CLUE_4 || itemSymbol == ENT_CLUE_2 || itemSymbol == ENT_CLUE_7) {
                                    cout << "You can't pick that up." << endl;
                                    return false;
                                }


                            bool consumed = (itemSymbol == ENT_ENERGY_PACK || itemSymbol == ENT_EMERGENCY_TOOLKIT
                                            || itemSymbol == ENT_OBSERVATION_TOKEN);


                            if (!consumed && inventoryCount >= MAX_INVENTORY_CAPACITY) {
                                cout << "Your inventory is full." << endl;
                                return false;
                            }


                            applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);


                            if (itemSymbol == ENT_ENERGY_PACK) {

                                applyResourceDelta(energy, time, BONUS_ENERGY_PACK, 0);
                            }
                            

                            if (itemSymbol == ENT_EMERGENCY_TOOLKIT) {
                                applyResourceDelta(energy, time, BONUS_EMERGENCY_TOOLKIT, 0);
                            }
                            if (itemSymbol == ENT_OBSERVATION_TOKEN) {
                                applyResourceDelta(energy, time, 0, BONUS_OBSERVATION_TOKEN);
                            }

                            if (!consumed) {
                                addItem(inventory, inventoryCount, itemSymbol);
                            }
                            if (itemSymbol == ENT_MASTER_KEY && !objectives[OBJ_MASTER_KEY]) {
                                objectives[OBJ_MASTER_KEY] = true;
                                applyScoreDelta(score, SCORE_KEY_COLLECT);
                            }

                            if (itemSymbol == ENT_LIFT_PASS && !objectives[OBJ_LIFT_PASS]) {
                                objectives[OBJ_LIFT_PASS] = true;
                                applyScoreDelta(score, SCORE_LIFT_PASS);
                            }

                            if (itemSymbol == ENT_FUSE) {
                                 objectives[OBJ_FUSE_COLLECTED] = true;
                                 }

                            if (itemSymbol == ENT_CAT_CARRIER) {
                                objectives[OBJ_CAT_CARRIER] = true; 
                                }

                            for (int i = pos; i < entityCount - 1; i++) {
                                roomEntities[f][r][i] = roomEntities[f][r][i + 1];
                            }
                            roomEntities[f][r][entityCount - 1] = ENT_NONE;
                            entityCount--;

                            cout << "You collected: " << getEntityName(itemSymbol) << endl;
                            return true;
                        }

bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES]){

                    if (itemSymbol == ENT_MEDICAL_KIT) {
                        if (!hasItem(inventory, inventoryCount, ENT_MEDICAL_KIT)) {
                            cout << "You don't have the Medical Kit." << endl;
                            return false;
                        }
                        if (currentFloor != 4 || currentRoom != 1) {
                            cout << "There is nobody to treat here." << endl;
                            return false;
                        }
                        if (objectives[OBJ_PASSENGER_RESCUED]) {
                            cout << "The passenger is already rescued." << endl;
                            return false;
                        }

                        objectives[OBJ_PASSENGER_RESCUED] = true;

                        applyScoreDelta(score, SCORE_RESCUE_PASSENGER);

                        removeItem(inventory, inventoryCount, ENT_MEDICAL_KIT);
                        cout << "You treated the passenger. Passenger rescued!" << endl;
                    }
                    else if (itemSymbol == ENT_CAT_CARRIER) {
                        if (!hasItem(inventory, inventoryCount, ENT_CAT_CARRIER)) {
                            cout << "You don't have the Cat Carrier." << endl;
                            return false;
                        }
                        if (currentFloor != 3 || currentRoom != 3) {
                            cout << "There is no cat here." << endl;
                            return false;
                        }
                        if (objectives[OBJ_CAT_SECURED]) {
                            cout << "The cat is already secured." << endl;
                            return false;
                        }
                        objectives[OBJ_CAT_SECURED] = true;
                        applyScoreDelta(score, SCORE_SECURE_CAT);
                        removeItem(inventory, inventoryCount, ENT_CAT_CARRIER);
                        cout << "You secured the cat in the carrier!" << endl;
                    }
                    else if (itemSymbol == ENT_FUSE) {
                        if (!hasItem(inventory, inventoryCount, ENT_FUSE)) {
                            cout << "You don't have the Fuse." << endl;
                            return false;
                        }
                        if (currentFloor != 3 || currentRoom != 4) {
                            cout << "There is no Control Panel here." << endl;
                            return false;
                        }
                        if (!installFuseControlPanel(inventory, inventoryCount, objectives, score)) {
                            cout << "The fuse could not be installed." << endl;
                            return false;
                        }
                        cout << "Fuse installed. Lift 2 works once you also have the Lift Pass." << endl;
                    }
                        else if (itemSymbol == ENT_CABINET_TRAIN_KEY) {
                            if (currentFloor != 5 || currentRoom != 2) {
                                cout << "The train is at the platform, F5-R2." << endl;
                                return false;
                            }
                            if (objectives[OBJ_TRAIN_PREPARED]) {
                                cout << "The train is already prepared." << endl;
                                return false;
                            }
                            if (!objectives[OBJ_TRAIN_KEY]) {
                                cout << "You need the Train Key first." << endl;
                                return false;
                            }
                            if (!objectives[OBJ_PASSENGER_RESCUED] || !objectives[OBJ_CAT_SECURED]) {
                                cout << "Rescue the passenger and the cat before leaving." << endl;
                                return false;
                            }
                            objectives[OBJ_TRAIN_PREPARED] = true;
                            applyScoreDelta(score, SCORE_PREPARE_TRAIN);
                            objectives[OBJ_MISSION_WON] = true;
                            applyScoreDelta(score, SCORE_MISSION_VICTORY);
                                                   cout << "The train departs. MISSION VICTORY!" << endl;
                        }
                    else {
                        cout << "You can't use that." << endl;
                        return false;
                    }

                    applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
                    return true;
                }

bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
                                bool objectives[NUM_OBJECTIVES], int& score,
                                char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                                int& entityCount){


                            bool cabinetHere = false;
                            for (int i = 0; i < entityCount; i++) {
                                if (roomEntities[currentFloor - 1][currentRoom - 1][i] == ENT_CABINET_TRAIN_KEY) {
                                    cabinetHere = true;
                                    break;
                                }
                            }
                            if (!cabinetHere) {
                                cout << "There is no cabinet here." << endl;
                                return false;
                            }


                            if (objectives[OBJ_CABINET_UNLOCKED]) {
                                cout << "The cabinet is already open." << endl;
                                return false;
                            }


                            if (!objectives[OBJ_CLUE_4] || !objectives[OBJ_CLUE_2] || !objectives[OBJ_CLUE_7]) {
                                cout << "You haven't found all the clues yet." << endl;
                                return false;
                            }


                            if (!verifyCabinetCode(code, objectives)) {
                                cout << "Wrong code." << endl;
                                return false;
                            }


                            objectives[OBJ_TRAIN_KEY] = true;
                            objectives[OBJ_CABINET_UNLOCKED] = true;

                            applyScoreDelta(score, SCORE_CABINET_UNLOCK);
                            applyScoreDelta(score, SCORE_TRAIN_KEY);
                            cout << "Code accepted! The cabinet opens and you take the Train Key." << endl;

                            return true;
                            
                        }

bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES]){
    if(objectives[OBJ_MISSION_WON]){
        return true;
    }
    else if(energy<=0 || time<=0){
        return true;
    }
    return false;
}
