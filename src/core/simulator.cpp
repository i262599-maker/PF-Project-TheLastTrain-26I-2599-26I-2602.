#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"

const char CONN_LIFT1 = 'T';
const char CONN_LIFT2 = 'X';
// Modular simulation loop using primitive variables
bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES]){
  if (objectives[OBJ_MISSION_WON] == 1){
        return 1;
      }
  if (objectives[OBJ_MISSION_FAILED] == 1){
      return 1;
    }
  if (energy <= 0){
    return 1;
  }
  if (time <= 0){
    return 1;
  }
  return 0;
}

bool handleMoveCommand(int targetFloor, int targetRoom, int& currentFloor, int& currentRoom, int& energy, int& time, const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, int& emergencyTripsLeft, bool lift2Operational){
  char connType = ' ';
  if (!isDirectlyConnected(currentFloor, currentRoom, targetFloor, targetRoom, horizontalConn, connType)){
    cout << "No Direct Path There." << endl;
    return 0;
  }
  if (!canTraverse(targetFloor, targetRoom, connType, inventory, inventoryCount, emergencyTripsLeft, lift2Operational)){
    cout << "You can't go through that..." << endl;
    return 0;
  }
  int dE;
  int dT;
  if (connType == CONN_WINDOW){
    dE = COST_MOVE_WINDOW_ENERGY;
    dT = COST_MOVE_WINDOW_TIME;
  }
  else if (connType == CONN_LIFT1 || connType == CONN_LIFT2){
    dE = COST_MOVE_LIFT_ENERGY;
    dT = COST_MOVE_LIFT_TIME;
  }
  else{
    dE = COST_MOVE_ORDINARY_ENERGY;
    dT = COST_MOVE_ORDINARY_TIME;
  }
  if (connType == CONN_LIFT2 && lift2Operational == 0){
    emergencyTripsLeft = emergencyTripsLeft - 1;
  }
    applyResourceDelta(energy, time, dE, dT);
    currentFloor = targetFloor;
    currentRoom = targetRoom;
    return 1;
}

bool handleInspectCommand(int currentFloor, int currentRoom, int& energy, int& time, const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCount, bool objectives[NUM_OBJECTIVES], int& score){
  if (currentFloor < 1 || currentFloor > NUM_FLOORS || currentRoom < 1 || currentRoom > ROOMS_PER_FLOOR){
      cout << "Invalid room." << endl;
      return 0;
  }
  applyResourceDelta(energy, time, COST_INSPECT_ENERGY, COST_INSPECT_TIME);
  renderRoomDetails(currentFloor, currentRoom, roomEntities, entityCount);
    for (int i = 0; i < entityCount && i < MAX_ENTITIES_PER_ROOM; i++){
      char symbol = roomEntities[currentFloor - 1][currentRoom - 1][i];
      if(symbol == ENT_CLUE_4 && objectives[OBJ_CLUE_4] == 0){
        objectives[OBJ_CLUE_4] = 1;
        applyScoreDelta(score, SCORE_CLUE_FOUND);
        cout << "You found clue digit 4!" << endl;
      }
      if(symbol == ENT_CLUE_2 && objectives[OBJ_CLUE_2] == 0){
        objectives[OBJ_CLUE_2] = 1;
        applyScoreDelta(score, SCORE_CLUE_FOUND);
        cout << "You found clue digit 2!" << endl;
      }
      if(symbol == ENT_CLUE_7 && objectives[OBJ_CLUE_7] == 0){
        objectives[OBJ_CLUE_7] = 1;
        applyScoreDelta(score, SCORE_CLUE_FOUND);
        cout << "You found clue digit 7!" << endl;
      }
    }
  return 1;
}

bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom, int& energy, int& time, int& score, char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int& entityCount, char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES]){
  
}
