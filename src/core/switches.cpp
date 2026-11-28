#include "switches.h"
#include "util.h"
#include "physics.h"

// Door lock mechanics, lifts, and cabinet verification without structures
// Locked Door (L): Connects F3-R1 - F3-R2. Traversal requires the Master Key in inventory.

bool canUseLift1(int fromFloor, int toFloor)
{
  if((fromFloor == 1 && toFloor == 2) || (fromFloor == 2 && toFloor == 1))
  {
    return true;
  }
  else
    return false;
  }

bool canUseLift2(int fromFloor, int toFloor, bool lift2Operational, int emergencyTripsLeft)
{
  if(lift2Operational == true)
  {
    if(((fromFloor == 2) && ((toFloor == 4) || (toFloor == 5))) || ((toFloor == 2) && ((fromFloor == 4) || (fromFloor == 5))))
      {return true;}
  else if (((fromFloor == 4) && (toFloor == 5)) || ((toFloor == 4) && (fromFloor == 5)))
    {return true;}
  else
    {return false;}
  }
  else if ((emergencyTripsLeft > 0))
  {
    if(((fromFloor == 2) && ((toFloor == 4) || (toFloor == 5))) || ((toFloor == 2) && ((fromFloor == 4) || (fromFloor == 5))))
      {return true;}
    else if (((fromFloor == 4) && (toFloor == 5)) || ((toFloor == 4) && (fromFloor == 5)))
      {return true;}
    else
      {return false;}
  }
  else return false;
}

bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount)
{
  for(int i = 0 ; i < inventoryCount ; i++ )
  {
    if(inventory[i] == ENT_MASTER_KEY )
      return true;
  }
  return false;
}

bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES], int& score)
{
  if (!hasItem(inventory, inventoryCount, ENT_FUSE))
  {
    return false;
  }
  removeItem(inventory, inventoryCount, ENT_FUSE);
  objectives[OBJ_FUSE_INSTALLED] = true;
  score += SCORE_INSTALL_FUSE;
  return true;
}

bool verifyCabinetCode(const char* enteredCode, const bool objectives[NUM_OBJECTIVES])
{
  if (objectives[OBJ_CLUE_4] == false || objectives[OBJ_CLUE_2] == false || objectives[OBJ_CLUE_7] == false){
    return false;
  }
  return stringEquals(enteredCode, "427");
}
