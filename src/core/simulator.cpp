#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include "level.h"
#include <iostream>
using namespace std;

const char CONN_LIFT1 = 'T';
const char CONN_LIFT2 = 'X';
// Modular simulation loop using primitive variables
void renderAsciiBuildingLive(int playerFloor, int playerRoom, const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]);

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
  if (currentFloor < 1 || currentFloor > NUM_FLOORS || currentRoom < 1 || currentRoom > ROOMS_PER_FLOOR){
      cout << "Invalid room." << endl;
      return 0;
  }
  int index = -1;
  for (int i = 0; i < entityCount && i < MAX_ENTITIES_PER_ROOM; i++){
    if (roomEntities[currentFloor-1][currentRoom-1][i] == itemSymbol){
      index = i;
      break;
    }
  }
  if (index == -1){
    cout << "Nothing like that here." << endl;
    return 0;
  }
  if (itemSymbol == ENT_CAT || itemSymbol == ENT_PASSENGER || itemSymbol == ENT_CONTROL_PANEL || itemSymbol == ENT_CABINET_TRAIN_KEY || itemSymbol == ENT_CLUE_4 || itemSymbol == ENT_CLUE_2 || itemSymbol == ENT_CLUE_7){
    cout << "You can't pick that up." << endl;
  return 0;
  }
  if (itemSymbol == ENT_ENERGY_PACK){
    applyResourceDelta(energy, time, BONUS_ENERGY_PACK, 0);
  }
  else if (itemSymbol == ENT_EMERGENCY_TOOLKIT){
    applyResourceDelta(energy, time, BONUS_EMERGENCY_TOOLKIT, 0);
  }
  else if (itemSymbol == ENT_OBSERVATION_TOKEN){
    applyResourceDelta(energy, time, 0, BONUS_OBSERVATION_TOKEN);
  }
  else if (!addItem(inventory, inventoryCount, itemSymbol)){
    cout << "Inventory full." << endl;
    return 0;
  }
  applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);
  for (int j = index; j < entityCount - 1; j++){
    roomEntities[currentFloor-1][currentRoom-1][j] = roomEntities[currentFloor-1][currentRoom-1][j+1];
  }
  entityCount--;
  if (itemSymbol == ENT_MASTER_KEY){
    objectives[OBJ_MASTER_KEY] = 1;
    applyScoreDelta(score, SCORE_KEY_COLLECT);
  }
  if (itemSymbol == ENT_FUSE){
    objectives[OBJ_FUSE_COLLECTED] = 1;
  }
  if (itemSymbol == ENT_LIFT_PASS){
    objectives[OBJ_LIFT_PASS] = 1;
    applyScoreDelta(score, SCORE_LIFT_PASS);
  }
  if (itemSymbol == ENT_CAT_CARRIER){
    objectives[OBJ_CAT_CARRIER] = 1;
  }
  return 1;
}

bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom, int& energy, int& time, int& score, char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES]){
  if(currentFloor < 1 || currentFloor > NUM_FLOORS || currentRoom < 1 || currentRoom > ROOMS_PER_FLOOR){
    cout << "Invalid Room." << endl;
    return 0;
  }
  if(itemSymbol == ENT_FUSE){
    if (currentFloor != 3 || currentRoom != 4){
      cout << "The Fuse goes in the Control Panel in F3-R4" << endl;
      return 0;
    }
    if(!hasItem(inventory, inventoryCount, ENT_FUSE)){
      cout << "You don't have the fuse." << endl;
      return 0;
    }
    removeItem(inventory, inventoryCount, ENT_FUSE);
    objectives[OBJ_FUSE_INSTALLED] = 1;
    applyScoreDelta(score, SCORE_INSTALL_FUSE);
    if(objectives[OBJ_LIFT_PASS] == 1){
      objectives[OBJ_LIFT2_ACTIVE] = 1;
    }
  }
  else if(itemSymbol == ENT_MEDICAL_KIT){
    if(currentFloor != 4 || currentRoom != 1){
      cout << "The Passenger is in F4-R1" << endl;
      return 0;
    }
    if(!hasItem(inventory, inventoryCount, ENT_MEDICAL_KIT)){
      cout << "You don't have the medical kit."<< endl;
      return 0;
    }
    removeItem(inventory, inventoryCount, ENT_MEDICAL_KIT);
    objectives[OBJ_PASSENGER_RESCUED] = 1;
    applyScoreDelta(score, SCORE_RESCUE_PASSENGER);
  }
  else if(itemSymbol == ENT_CAT_CARRIER){
    if(currentFloor != 3 || currentRoom != 3){
      cout << "The Cat is in F3-R3" << endl;
      return 0;
    }
    if(!hasItem(inventory, inventoryCount, ENT_CAT_CARRIER)){
      cout << "You Dont have Cat carrier." << endl;
      return 0;
    }
    removeItem(inventory, inventoryCount, ENT_CAT_CARRIER);
    objectives[OBJ_CAT_SECURED] = 1;
    applyScoreDelta(score, SCORE_SECURE_CAT);
  }
  else if(itemSymbol == ENT_CABINET_TRAIN_KEY){
    if(currentFloor != 5 || currentRoom != 2){
      cout << "The train is at F5-R2." << endl;
      return 0;
    }
    if(objectives[OBJ_TRAIN_KEY] == 0){
      cout << "You don't have the Train Key." << endl;
      return 0;
    }
    objectives[OBJ_TRAIN_PREPARED] = 1;
    objectives[OBJ_MISSION_WON] = 1;
    applyScoreDelta(score, SCORE_PREPARE_TRAIN);
    applyScoreDelta(score, SCORE_MISSION_VICTORY);
  }
  else{
    cout << "You can't use that here." << endl;
    return 0;
  }
  applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
  return 1;
}

bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom, bool objectives[NUM_OBJECTIVES], int& score, char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int& entityCount){
  if(currentFloor != 5 || currentRoom != 1){
    cout << "The Cabinet is in F5-R1" << endl;
    return 0;
  }
  if(objectives[OBJ_CABINET_UNLOCKED] == 1){
    cout << "Already Opened" << endl;
    return 0;
  }
  if(objectives[OBJ_CLUE_4] == 0 || objectives[OBJ_CLUE_2] == 0 || objectives[OBJ_CLUE_7] == 0){
    cout << "You haven't found all clues yet!" << endl;
    return 0;
  }
  if(!stringEquals(code, "427")){
    cout << "Wrong CODE!" << endl;
    return 0;
  }
  objectives[OBJ_CABINET_UNLOCKED] = 1;
  objectives[OBJ_TRAIN_KEY] = 1;
  applyScoreDelta(score, SCORE_CABINET_UNLOCK);
  applyScoreDelta(score, SCORE_TRAIN_KEY);
  cout << "The Cabinet opens..."<< endl << "YOU GOT THE TRAIN KEY!" << endl;
  int index = -1;
  for(int i = 0; i < entityCount && i < MAX_ENTITIES_PER_ROOM; i++){
    if(roomEntities[4][0][i] == ENT_CABINET_TRAIN_KEY){
      index = i;
      break;
    }
  }
  if(index != -1){
    for(int j = index; j < entityCount - 1; j++){
      roomEntities[4][0][j] = roomEntities[4][0][j + 1];
    }
    entityCount = entityCount - 1;
    roomEntities[4][0][entityCount] = ENT_NONE;
  }
  return 1;
}

void runSimulation(int& playerFloor, int& playerRoom, int& energy, int& time, int& score, char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft, char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
  if(validateStartingRoom(playerFloor, playerRoom, horizontalConn) == 0){
    cout << "Invalid Starting Room" << endl;
    return;
  }
  char command[MAX_NAME_LEN];
  char code[MAX_NAME_LEN];
  char itemSymbol;
  int targetFloor, targetRoom;
  bool lift2Operational;
  while(checkEndConditions(energy, time, objectives) == 0){
    lift2Operational = objectives[OBJ_FUSE_INSTALLED] && objectives[OBJ_LIFT_PASS];
    objectives[OBJ_LIFT2_ACTIVE] = lift2Operational;
    renderDashboard(playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, emergencyTripsLeft);
    renderAsciiBuildingLive(playerFloor, playerRoom, roomEntities, entityCounts);
    renderAsciiBuilding(playerFloor, playerRoom);
    cout << "Command (move, inspect, collect, use, unlock, status, save, legend, help, quit): ";
    cin >> command;
    if(!cin){
      objectives[OBJ_MISSION_FAILED] = 1;
      break;
    }
    clearScreen();
    if(stringEquals(command, "move")){
      cin >> targetFloor;
      cin >> targetRoom;
      if(!cin){
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Enter 2 numbers." << endl;
      }
      else{
        handleMoveCommand(targetFloor, targetRoom, playerFloor, playerRoom, energy, time, horizontalConn, inventory, inventoryCount, emergencyTripsLeft, lift2Operational);
      }
    }
    else if(stringEquals(command, "inspect")){
      handleInspectCommand(playerFloor, playerRoom, energy, time, roomEntities, entityCounts[playerFloor-1][playerRoom-1], objectives, score);
    }
    else if(stringEquals(command, "collect")){
      cin >> itemSymbol;
      bool ok = handleCollectCommand(itemSymbol, playerFloor, playerRoom, energy, time, score, roomEntities, entityCounts[playerFloor-1][playerRoom-1], inventory, inventoryCount, objectives);
      if(ok && itemSymbol == ENT_EMERGENCY_CARD && emergencyTripsLeft == 0){
        emergencyTripsLeft = 3;
      }
    }
    else if(stringEquals(command, "use")){
      cin >> itemSymbol;
      handleUseCommand(itemSymbol, playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, objectives);
    }
    else if(stringEquals(command, "unlock")){
      cin >> code;
      bool ok =  handleUnlockCabinetCommand(code, playerFloor, playerRoom, objectives, score, roomEntities, entityCounts[4][0]);
      if(ok){
        applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
      }
    }
    else if(stringEquals(command, "status")){
      renderObjectivesChecklist(objectives);
    }
    else if(stringEquals(command, "save")){
      if(saveGameStateToFile("out/savegame.txt", playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, objectives, emergencyTripsLeft, roomEntities, entityCounts)){
        cout << "Game saved." << endl;
      }
      else{
        cout << "Save failed." << endl;
      }
  }
    else if(stringEquals(command, "legend")){
      const char symbols[] = {ENT_MASTER_KEY, ENT_ENERGY_PACK, ENT_EMERGENCY_TOOLKIT, ENT_CLUE_4, ENT_FUSE, ENT_CAT, ENT_CONTROL_PANEL, ENT_LIFT_PASS, ENT_PASSENGER, ENT_MEDICAL_KIT, ENT_EMERGENCY_CARD, ENT_CLUE_2, ENT_CLUE_7, ENT_CABINET_TRAIN_KEY, ENT_CAT_CARRIER, ENT_OBSERVATION_TOKEN};
      cout << "Symbols:" << endl;
      for(int i = 0; i < 16; i++){
        cout << " " << symbols[i] << " " << getEntityName(symbols[i]) << endl;
      }
      cout << " " << "D door" << endl << " " <<  "W window" << endl << " " << "L locked door" << endl << " " <<  "# wall" << endl << " " << "S1 Staircase connecting F1-R1 and F2-R1" << endl << " " << "S2 Staircase connecting F2-R1 and F3-R1" << endl << " " << "S3 = Staircase connecting F4-R1 and F5-R1" << endl << " " << "L1 = Lift 1 (Floors 1 and 2)" << endl << " " << "L2  Lift 2 (Floors 2, 4 and 5)" << endl;
    }
    else if(stringEquals(command, "help")){
      cout << endl;
      cout << "===============THE LAST TRAIN=================" << endl;
      cout << "-------------------------------------------" << endl;
      cout << "The last train of the night leaves in minutes." << endl;
      cout << "A power failure has frozen the station: the" << endl;
      cout << "lifts are dead, the cabinet holding the Train" << endl;
      cout << "Key is sealed, and the building is empty..." << endl;
      cout << "almost. Somewhere inside, an injured passenger" << endl;
      cout << "waits for help, and a frightened cat is" << endl;
      cout << "trapped behind a window." << endl;
      cout << endl;
      cout << "Your strength and time are running out. Find" << endl;
      cout << "the Master Key, restore the lift, piece together" << endl;
      cout << "the code, and reach Platform F5-R2 before the" << endl;
      cout << "train leaves without you." << endl;
      cout << "-------------------------------------------" << endl << endl;
    }
    else if(stringEquals(command, "quit")){
      objectives[OBJ_MISSION_FAILED] = 1;
    }
    else{
      cout << "Unknown Command." << endl;
    }
  }
  if (objectives[OBJ_MISSION_WON] == 0){
    objectives[OBJ_MISSION_FAILED] = 1;
  }
  cout << "GAME OVER" << endl;
  if (objectives[OBJ_MISSION_WON] == 1){
  cout << "VICTORY! Final score: " << score << endl;
  }
  else{
    cout << "DEFEAT. Final score: " << score << endl;
  }
  writeGameSummaryReport("out/game_summary.txt", score, energy, time, objectives, objectives[OBJ_MISSION_WON]);
}
