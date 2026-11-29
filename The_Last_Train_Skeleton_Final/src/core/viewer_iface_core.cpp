#include "viewer_iface.h"
#include "util.h"
#include<iostream>

using namespace std;

// Terminal UI and dashboard rendering using primitive parameters

    void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES]){
    const char* labels[NUM_OBJECTIVES] = {
        "Master Key collected",
        "Clue digit 4 found",
        "Clue digit 2 found",
        "Clue digit 7 found",
        "Cabinet unlocked",
        "Train Key collected",
        "Fuse collected",
        "Fuse installed",
        "Lift Pass collected",
        "Lift 2 active",
        "Passenger rescued",
        "Cat Carrier collected",
        "Cat secured",
        "Train prepared",
        "Mission won",
        "Mission failed"
    };

    cout << "\n========----OBJECTIVES----========" << endl;
    for(int i = 0; i < NUM_OBJECTIVES; i++){
        if(objectives[i]){
            cout << "[X] ";
        }
        else{
            cout << "[ ] ";
        }
        cout << labels[i] << endl;
    }

}
    
    void renderDashboard(int playerFloor, int playerRoom, int energy, int time, int score, const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, int emergencyTripsLeft){
        cout << "=====STATUS=====" << endl;
        cout << "Location: F" << playerFloor << "-R" << playerRoom << endl;
        cout << "Energy: " << energy << "/" << MAX_ENERGY << endl;
        cout << "Time: " << time << "/" << MAX_TIME << endl;
        cout << "Emergency trips left: " << emergencyTripsLeft << endl;
        cout << "Score: " << score << endl;

        cout << "Inventory: ";
        if(inventoryCount == 0){
            cout << "(empty)";
        }
        for(int i = 0; i < inventoryCount; i++){
            cout << inventory[i] << " ";
        }
        cout << endl;

    }

    void renderRoomDetails(int floor, int room, const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCount){
    if(floor < 1 || floor > NUM_FLOORS || room < 1 || room > ROOMS_PER_FLOOR){
        cout << "Invalid room." << endl;
        return;
    }
    if(entityCount > MAX_ENTITIES_PER_ROOM){
        entityCount = MAX_ENTITIES_PER_ROOM;
    }
    cout << "=======Room F" << floor << "-R" << room << " ========" << endl;
    if(entityCount <= 0){
        cout << "Nothing here" << endl;
        return;
    }
    for(int i = 0; i < entityCount; i++){
        cout << roomEntities[floor - 1][room - 1][i] << endl;
    }

    }

    void renderAsciiBuilding(int playerFloor, int playerRoom){
        cout<<"   ";
        for(int r = 1; r <= ROOMS_PER_FLOOR; r++){
        cout << " R" << r << "   ";
    }
        cout << endl;

        for(int f = NUM_FLOORS; f >= 1; f--){

        cout << "F" << f << " ";
        
          for(int r = 1; r <= ROOMS_PER_FLOOR; r++){ 

            if(f == playerFloor && r == playerRoom){
                cout << "[ P ] ";
            }
            else{
                cout << "[   ] ";
            }
        }

            cout << endl;

    }

}

