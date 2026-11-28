#include "physics.h"
#include "util.h"

// Movement validation and resource adjustments without structures
const char CONN_STAIRS = 'S';
const char CONN_LIFT1  = 'T';
const char CONN_LIFT2  = 'X';

bool isDirectlyConnected(int fromF, int fromR, int toF, int toR, const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char& outConnType){
	if (fromF < 1 || fromF > NUM_FLOORS || toF > NUM_FLOORS || toF < 1){
		return 0;
	}
	if (fromR < 1 || fromR > ROOMS_PER_FLOOR || toR > ROOMS_PER_FLOOR || toR < 1){
		return 0;
	}
	if (fromF == toF && fromR == toR){
		return 0;
	}
	if (fromF == toF){
		if (fromR - toR == 1 || toR - fromR == 1){
			int smaller = fromR;
			if (toR < smaller){
				smaller = toR;
			}
			char d = horizontalConn[fromF-1][smaller-1];
			if (d == CONN_NONE || d == CONN_SOLID_WALL){
				return 0;
			}
			outConnType = d;
			return 1;
		}
		return 0;
	}
	if (fromR == 1 && toR == 1 && (fromF-toF == 1 || toF-fromF == 1)){
		int lower = fromF;
		if (toF < lower){
			lower = toF;
		}
		if (lower==1 || lower == 2 || lower == 4){
			outConnType = CONN_STAIRS;
			return 1;
		}
	}
	if ((fromF == 1 || fromF == 2) && (toF == 1 || toF == 2) && (fromR == 2 || fromR == 3) && (toR == 2 || toR == 3)){
		outConnType = CONN_LIFT1;
		return 1;
	}
	if (fromR == 4 && toR == 4 && (fromF == 2 || fromF == 4 || fromF == 5) && (toF == 2 || toF == 4 || toF == 5)){
		outConnType = CONN_LIFT2;
		return 1;
	}
	return 0;
}

bool canTraverse(int targetFloor, int targetRoom, char connType, const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, int emergencyTripsLeft, bool lift2Operational){
	if (targetFloor < 1 || targetFloor > NUM_FLOORS || targetRoom < 1 || targetRoom > ROOMS_PER_FLOOR){
		return 0;
	}
	if (connType == 'D' || connType == 'W' || connType == 'S' || connType == 'T'){
		return 1;
	}
	if (connType == 'L'){
		return hasItem(inventory, inventoryCount, '<');
	}
	if (connType == 'X'){
		if (lift2Operational == 1){
			return 1;
		}
		if (emergencyTripsLeft > 0){
			return 1;
		}
		return 0;
	}
	return 0;
}

bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, char itemSymbol){
	for (int i = 0; i < inventoryCount; i++){
		if (inventory[i] == itemSymbol)
			return 1;
	}
	return 0;
}

bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol){
	if (inventoryCount >= MAX_INVENTORY_CAPACITY){
		return 0;
	}
	inventory[inventoryCount] = itemSymbol;
	inventoryCount = inventoryCount + 1;
	return true;
}

bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol){
	int index = -1;
	for (int i = 0; i < inventoryCount; i++){
		if (inventory[i] == itemSymbol){
			index = i;
			break;
		}
	}
	if (index == -1){
		return 0;
	}
	for (int j = index; j < inventoryCount - 1; j++){
		inventory[j] = inventory[j + 1];
	}
	inventoryCount = inventoryCount - 1;
	return 1;
}

void applyResourceDelta(int& energy, int& time, int deltaEnergy, int deltaTime){
	energy = energy + deltaEnergy;
	time   = time + deltaTime;
	energy = clampInt(energy, 0, MAX_ENERGY);
	time = clampInt(time, 0, MAX_TIME); 
}

void applyScoreDelta(int& score, int deltaScore){
	score = score + deltaScore;
}
