#include "physics.h"
#include "util.h"

// Movement validation and resource adjustments without structures

bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, char itemSymbol){

    for(int i = 0; i < inventoryCount; i++){
        if(inventory[i] == itemSymbol){
            return true;
        }

    }

    return false;

}

bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol){

    if(inventoryCount >= MAX_INVENTORY_CAPACITY) {
        return false;
    }

    inventory[inventoryCount] = itemSymbol;
    inventoryCount = inventoryCount + 1;
    return true;

}

bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol){
    
    int found = -1;

    for(int i = 0; i < inventoryCount; i++){
        if(inventory[i] == itemSymbol){
            found = i; 
            break;
        }
    }

    if(found == -1){
        return false;
        
    }

    for(int i = found; i < inventoryCount-1; i++){
        inventory[i] = inventory[i + 1];
    }

    inventoryCount = inventoryCount - 1;
    return true;
}

void applyResourceDelta(int& energy, int& time, int deltaEnergy, int deltaTime){
    energy = energy + deltaEnergy;
    time = time + deltaTime;

    if(energy > MAX_ENERGY){
        energy = MAX_ENERGY;
    }
    if(energy < 0){
        energy = 0;
    }

    if(time > MAX_TIME){
        time = MAX_TIME;
    }
    if(time < 0){
        time = 0;
    }

}
void applyScoreDelta(int& score, int deltaScore){
    score = score + deltaScore;

}

bool isDirectlyConnected(int fromF, int fromR, int toF, int toR, const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char& outConnType){
    // reject bad input 
    if(fromF < 1 || fromF > NUM_FLOORS || toF < 1 || toF > NUM_FLOORS || fromR < 1 || fromR > ROOMS_PER_FLOOR || toR < 1 || toR > ROOMS_PER_FLOOR){
    return false;
    }
    if(fromF == toF && fromR == toR){
    return false;
    }
    //same floor
    if(fromF == toF){
        int diff = fromR - toR;
        if(diff != 1 && diff != -1){
            return false;
        }
    
    int lower = fromR;
    if(toR < fromR){
        lower = toR;
    }

    outConnType = horizontalConn[fromF - 1][lower - 1];
    return (outConnType != CONN_NONE);
}

    // different floors

    int lowR = fromR;
    int lowF = fromF;
    int highR = toR;
    int highF = toF;
    if(fromF > toF){
        lowF = toF;
        lowR = toR;
        highF = fromF;
        highR = fromR;
    }
    // stairs, room 1 to room 1 (floors 1-2, 2-3, 4-5)
    if(((lowF == 1 && highF == 2) || (lowF == 2 && highF == 3) || (lowF == 4 && highF == 5)) && (lowR == 1 && highR == 1)){
        outConnType = CONN_STAIRS;
        return true;
    }

    //lift1,  rooms 2 or 3, floors 1 and 2
    if(lowF == 1 && highF == 2 && (lowR == 2 || lowR == 3) && (highR == 2 || highR == 3)){
        outConnType = CONN_LIFT1;
        return true;
    }

    //lift2, room 4, floors 2, 4 and 5 (skips floor 3)
    if(((lowF == 2 && highF == 4) || (lowF == 2 && highF == 5) || (lowF == 4 && highF == 5)) && (lowR == 4 && highR == 4)){
        outConnType = CONN_LIFT2;
        return true;
    }

    return false;

}

bool canTraverse(int targetFloor, int targetRoom, char connType, const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, int emergencyTripsLeft, bool lift2Operational){
    
    if(targetFloor < 1 || targetFloor > NUM_FLOORS || targetRoom < 1 || targetRoom > ROOMS_PER_FLOOR){
        return false;
    }

    if(connType == CONN_SOLID_WALL){
        return false;
    }
    else if(connType == CONN_LOCKED_DOOR){
        return hasItem(inventory, inventoryCount, ENT_MASTER_KEY);
    }
    else if(connType == CONN_LIFT2){
        return (lift2Operational || emergencyTripsLeft > 0);
    }
    else{
        return true;
    }
}

