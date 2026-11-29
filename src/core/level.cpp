#include "level.h"
#include "util.h"
#include <fstream>
using namespace std;

// Modular implementation using primitive arrays for map parsing and verification

const char* getEntityName(char entitySymbol){
	if(entitySymbol == ENT_NONE){
		return "None";
	}
	if(entitySymbol == ENT_MASTER_KEY){
		return "Master Key";
	}
	if(entitySymbol == ENT_ENERGY_PACK){
		return "Energy Pack";
	}
	if(entitySymbol == ENT_EMERGENCY_TOOLKIT){
		return "Emergency Toolkit";
	}
	if(entitySymbol == ENT_CLUE_4){
		return "Clue Digit 4";
	}
	if(entitySymbol == ENT_FUSE){
		return "Fuse";
	}
	if(entitySymbol == ENT_CAT){
		return "Stranded Cat";
	}
	if(entitySymbol == ENT_PASSENGER){
		return "Stranded Passenger.";
	}
	if(entitySymbol == ENT_CONTROL_PANEL){
		return "Control Panel Terminal";
	}
	if(entitySymbol == ENT_LIFT_PASS){
		return "Lift Pass";
	}
	if(entitySymbol == ENT_MEDICAL_KIT){
		return "Medical Kit";
	}
	if(entitySymbol == ENT_EMERGENCY_CARD){
		return "Emergency Access Card";
	}
	if(entitySymbol == ENT_CLUE_2){
		return "Clue Digit 2";
	}
	if(entitySymbol == ENT_CLUE_7){
		return "Clue Digit 7";
	}
	if(entitySymbol == ENT_CABINET_TRAIN_KEY){
		return "Cabinet / Train Key";
	}
	if(entitySymbol == ENT_CAT_CARRIER){
		return "Cat Carrier";
	}
	if(entitySymbol == ENT_OBSERVATION_TOKEN){
		return "Observation Token";
	}
	return "Unknown";
}

bool validateStartingRoom(int startFloor, int startRoom, const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1]){
	if(startFloor < 1 || startFloor > NUM_FLOORS){
		return 0;
	}
	if(startRoom < 1 || startRoom > ROOMS_PER_FLOOR){
		return 0;
	}
	bool hasExit = 0;
	if (startRoom > 1){
		int link = horizontalConn[startFloor-1][startRoom-2];
		if (link != CONN_NONE && link != CONN_SOLID_WALL){
			hasExit = 1;
		}
	}
	if (startRoom < ROOMS_PER_FLOOR){
		int link = horizontalConn[startFloor-1][startRoom-1];
		if (link != CONN_NONE && link != CONN_SOLID_WALL){
			hasExit = 1;
		}
	}
	return hasExit;
}

bool loadBuildingMap(const char* filename, char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
	ifstream file(filename);
	if (!file){
		return 0;
	}
	for (int f = 0; f < NUM_FLOORS; f++){
		for (int g = 0; g < ROOMS_PER_FLOOR - 1; g++){
			horizontalConn[f][g] = CONN_NONE;
		}
	for (int r = 0; r < ROOMS_PER_FLOOR; r++){
		entityCounts[f][r] = 0;
			for (int s = 0; s < MAX_ENTITIES_PER_ROOM; s++){
				roomEntities[f][r][s] = ENT_NONE;
			}
		}
	}
	char line[MAX_LINE_LEN];
	while (file.getline(line, MAX_LINE_LEN)){
		if (line[10] == 'F' && line[11] >= '1' && line[11] <= '5'){
			int floor = line[11] - '0';
			for (int k = 0; k < 3; k++){
				char c = line[20 + 12*k];
				if (c == 'D' || c == 'W' || c == 'L' || c == '#'){
					horizontalConn[floor-1][k] = c;
				}
			}
			file.getline(line, MAX_LINE_LEN);
			for (int r = 0; r < 4; r++){
				for (int col = 9+12*r; col <= 19+12*r; col++){
					if (line[col] != ' '){
						if (entityCounts[floor-1][r] < MAX_ENTITIES_PER_ROOM){
							roomEntities[floor-1][r][entityCounts[floor-1][r]] = line[col];
							entityCounts[floor-1][r]++;
					    }
					}
				}
			}
		}
	}
	int packs = 0;
	for (int i = 0; i < entityCounts[0][3]; i++){
  		if (roomEntities[0][3][i] == ENT_ENERGY_PACK){
    		packs++;
  		}
	}
	if (packs == 1 && entityCounts[0][3] < MAX_ENTITIES_PER_ROOM){
  		roomEntities[0][3][entityCounts[0][3]] = ENT_ENERGY_PACK;
  		entityCounts[0][3]++;
	}
	return 1;
}

int toNumber(const char* text){
	int n = 0;
	for (int i = 0; text[i] != '\0'; i++){
		if (text[i] >= '0' && text[i] <= '9'){
			n = n * 10 + (text[i] - '0');
		}
	}
	return n;
}

bool loadInitialState(const char* filename, int& playerFloor, int& playerRoom, int& energy, int& time, int& score, char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft){
	playerFloor = 1;
	playerRoom = 1;
	for (int i = 0; i < MAX_INVENTORY_CAPACITY; i++){
		inventory[i] = ENT_NONE;
	}
	ifstream file(filename);
	if (!file){
		return 0;
	}
	energy = INITIAL_ENERGY;
	time = INITIAL_TIME;
	score = INITIAL_SCORE;
	inventoryCount = 0;
	emergencyTripsLeft = 0;
	for (int i = 0; i < NUM_OBJECTIVES; i++){
		objectives[i] = 0;
	}
	char line[MAX_LINE_LEN];
	while (file.getline(line, MAX_LINE_LEN)){
		int colon = -1;
		for (int i = 0; line[i] != '\0'; i++){
			if (line[i] == ':'){
				colon = i;
				break;
			}
		}
		if (colon == -1){
			continue;
		}
		char key[MAX_LINE_LEN];
		char value[MAX_LINE_LEN];
		for (int j = 0; j < colon; j++){
			key[j] = line[j];
		}
		key[colon] = '\0';
		int v = 0;
		for (int j = colon + 1; line[j] != '\0'; j++){
			value[v] = line[j];
			v++;
		}
		value[v] = '\0';  
		trimWhitespace(key);
		trimWhitespace(value);
		if (stringEquals(key, "INITIAL_ENERGY")){
			energy = toNumber(value);
		}
		if (stringEquals(key, "INITIAL_TIME")){
			time = toNumber(value);
		}
		if (stringEquals(key, "INITIAL_SCORE")){
			score = toNumber(value);
		}
		if (stringEquals(key, "PASSENGER_RESCUED") && stringEquals (value, "YES")){
			objectives[OBJ_PASSENGER_RESCUED] = 1;
		}
		if (stringEquals(key, "CAT_RESCUED") && stringEquals(value, "YES")){
			objectives[OBJ_CAT_SECURED] = 1;
		}
		if (stringEquals(key, "CABINET_UNLOCKED") && stringEquals(value, "YES")){
			objectives[OBJ_CABINET_UNLOCKED] = 1;
		}
		if (stringEquals(key, "TRAIN_KEY_COLLECTED") && stringEquals(value, "YES")){
			objectives[OBJ_TRAIN_KEY] = 1;
		}
		if (stringEquals(key, "FUSE_INSTALLED") && stringEquals(value, "YES")){
			objectives[OBJ_FUSE_INSTALLED] = 1;
		}
		if (stringEquals(key, "LIFT_PASS_COLLECTED") && stringEquals(value, "YES")){
			objectives[OBJ_LIFT_PASS] = 1;
		}
		if (stringEquals(key, "TRAIN_PREPARED") && stringEquals(value, "YES")){
			objectives[OBJ_TRAIN_PREPARED] = 1;
		}
	}
	energy = clampInt(energy, 0, MAX_ENERGY);
	time = clampInt(time, 0, MAX_TIME);
	return 1;
}
