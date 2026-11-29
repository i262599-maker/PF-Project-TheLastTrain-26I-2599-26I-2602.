#include "viewer_iface.h"
#include "util.h"
#include "level.h"
#include <iostream>
#include <fstream>
using namespace std;

// Terminal UI and dashboard rendering using primitive parameters
void renderDashboard(int playerFloor, int playerRoom, int energy, int time, int score, const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, int emergencyTripsLeft){
  cout << "-----------------" << endl;
  cout << "Location: F" << playerFloor << "-R" << playerRoom << endl;
  cout << "Energy: " << energy << " / " << MAX_ENERGY << endl;
  cout << "Time: " << time << " / " << MAX_TIME << endl;
  cout << "Score: " << score << endl;
  cout << "Emergency trips: " << emergencyTripsLeft << endl;
  cout << "Inventory: " << endl;
  if (inventoryCount == 0){
    cout << "empty" << endl;
  }
  else{
    for(int i = 0; i < inventoryCount; i++){
      cout << " " << getEntityName(inventory[i]) << endl;
    }
  }
  cout << "-----------------" << endl;
}

void renderRoomDetails(int floor, int room, const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCount){
  if (floor < 1 || floor > NUM_FLOORS || room < 1 || room > ROOMS_PER_FLOOR){
    cout << "Invalid room." << endl;
    return;
  }
  cout << "Room F" << floor << "-R" << room << endl;
  if (entityCount == 0){
    cout << "Nothing here." << endl;
  }
  else{
    for(int i = 0; i < entityCount ;i++){
      char symbol = roomEntities[floor - 1][room - 1][i];
      cout << " " << symbol << " " << getEntityName(symbol) << endl;
    }
  }
}

void renderAsciiBuildingLive(int playerFloor, int playerRoom, const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
  ifstream file("data/building.txt");
  if (!file){
    renderAsciiBuilding(playerFloor, playerRoom);
    return;
  }
  char line[MAX_LINE_LEN];
  bool itemRow = false;
  int labelFloor = 0;
  while (file.getline(line, MAX_LINE_LEN)){
    if (line[0] == 'D' && line[1] == ' '){
      break;
    }
    if (itemRow){
      for (int r = 0; r < ROOMS_PER_FLOOR; r++){
        for (int col = 9 + 12 * r; col <= (19 + 12 * r) && line[col] != '\0'; col++){
          line[col] = ' ';
        }
        int drawn = 0;
        for (int i = 0; i < entityCounts[labelFloor - 1][r] && i < MAX_ENTITIES_PER_ROOM; i++){
          bool seen = false;
          for (int j = 0; j < i; j++){
            if (roomEntities[labelFloor - 1][r][j] == roomEntities[labelFloor - 1][r][i]){
              seen = true;
            }
          }
          if (!seen){
            int col = 10 + 12 * r + 2 * drawn;
            if (line[col] != '\0'){
              line[col] = roomEntities[labelFloor - 1][r][i];
            }
            drawn++;
          }
        }
      }
      itemRow = false;
    }
    else if (line[10] == 'F' && line[11] >= '1' && line[11] <= '5'){
      labelFloor = line[11] - '0';
      if (labelFloor == playerFloor && playerRoom >= 1 && playerRoom <= ROOMS_PER_FLOOR){
        int start = 10 + 12 * (playerRoom - 1);
        line[start]     = ' ';
        line[start + 1] = 'Y';
        line[start + 2] = 'O';
        line[start + 3] = 'U';
        line[start + 4] = ' ';
      }
      itemRow = true;
    }
    cout << line << endl;
  }
}

void renderAsciiBuilding(int playerFloor, int playerRoom){
  cout << "Mini-Map" << endl;
  for(int floor = NUM_FLOORS; floor >= 1; floor--){
    cout << "Floor" << floor << " ";
    for(int room = 1; room <= ROOMS_PER_FLOOR; room++){
      if(floor == playerFloor && room == playerRoom){
        cout << "[P]";
      }
      else{
        cout << "[ ]";
      }
    }
    cout << endl;
  }
}

const char* getObjectiveName(int index){
  if (index == OBJ_MASTER_KEY){
    return "Master Key collected";
  }
  if (index == OBJ_CLUE_4){
    return "Clue digit 4 found";
  }
  if (index == OBJ_CLUE_2){
    return "Clue digit 2 found";
  }
  if (index == OBJ_CLUE_7){
    return "Clue digit 7 found";
  }
  if (index == OBJ_CABINET_UNLOCKED){
    return "Cabinet unlocked";
  }
  if (index == OBJ_TRAIN_KEY){
    return "Train Key acquired";
  }
  if (index == OBJ_FUSE_COLLECTED){
    return "Fuse collected";
  }
  if (index == OBJ_FUSE_INSTALLED){
    return "Fuse installed";
  }
  if (index == OBJ_LIFT_PASS){
    return "Lift Pass collected";
  }
  if (index == OBJ_LIFT2_ACTIVE){
    return "Lift 2 active";
  }
  if (index == OBJ_PASSENGER_RESCUED){
    return "Passenger rescued";
  }
  if (index == OBJ_CAT_CARRIER){
    return "Cat Carrier collected";
  }
  if (index == OBJ_CAT_SECURED){
    return "Cat secured";
  }
  if (index == OBJ_TRAIN_PREPARED){
    return "Train prepared";
  }
  if (index == OBJ_MISSION_WON){
    return "Mission won";
  }
  if (index == OBJ_MISSION_FAILED){
    return "Mission failed";
  }
  return "Unknown";
}

void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES]){
  cout << "Objectives:" << endl;
  for(int i = 0; i < NUM_OBJECTIVES; i++){
    if (objectives[i] == 1){
      cout << "[X]";
    }
    else{
      cout << "[ ]";
    }
    cout << " " << getObjectiveName(i) << endl;
  }
}
