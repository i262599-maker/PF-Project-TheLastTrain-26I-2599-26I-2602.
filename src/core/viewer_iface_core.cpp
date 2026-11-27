#include "viewer_iface.h"
#include "util.h"
#include "level.h"
#include <iostream>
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
  cout << "-----------" << endl;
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

void renderAsciiBuilding(int playerFloor, int playerRoom){
  for(int floor = NUM_FLOORS; floor >= 1; floor--){
    cout << "F" << floor << " ";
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

void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES]){
  cout << "Objectives:" << endl;
  for(int i = 0; i < NUM_OBJECTIVES; i++){
    if (objectives[i] == 1){
      cout << "[X]";
    }
    else{
      cout << "[ ]";
    }
    cout << objectives[i] << endl;
  }
}
