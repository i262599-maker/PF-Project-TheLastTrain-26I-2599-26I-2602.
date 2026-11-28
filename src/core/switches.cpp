                        #include "switches.h"
                        #include "util.h"
                        bool canUseLift1(int fromFloor, int toFloor)
                        {
                                if(((fromFloor == 1 ) && ( toFloor == 2) || ( fromFloor == 2 ) && ( toFloor == 1))) 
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

                        bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount);
                        {

                        for(int i = 0 ; i < inventoryCount ; i++ )
                        {
                                if(inventory[i] == ENT_MASTER_KEY )
                                return true;
                        }

                        if(inventoryCount == 0)
                        {return false;}

                        }

                        bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                                        bool objectives[NUM_OBJECTIVES], int& score);
                        {
                                for (int j = 0 ; j < inventoryCount ; j++)
                                {
                                if(inventory[j] == ENT_FUSE )
                                {        score += 20;
                                        return true;
                                }
                                
                                        if(inventoryCount == 0)
                                        {return false;}                
                        
                                }
                        }

                        bool verifyCabinetCode(const char* enteredCode, const bool objectives[NUM_OBJECTIVES]);
                        {

                                if ((objectives[OBJ_CLUE_4] == true) && (objectives[OBJ_CLUE_2] == true) && (objectives[OBJ_CLUE_7] == true))
                                {
                                        
                                        if(objectives[OBJ_CABINET_UNLOCKED] == true)
                                        {
                                                if ((enteredCode[0] == '4') && (enteredCode[1] == '2') && (enteredCode[2] == '7'))
                                                return true;    

                                        }
                                        else return false;
                                }
                                else return false;
                                

                        }
                        // Door lock mechanics, lifts, and cabinet verification without structures


                // Locked Door (L): Connects F3-R1 - F3-R2. Traversal requires the Master Key in 
                inventory.


