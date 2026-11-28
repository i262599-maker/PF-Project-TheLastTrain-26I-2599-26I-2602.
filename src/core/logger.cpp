#include<iostream>
#include"logger.h"
#include "util.h"
#include<fstream>
using namespace std;
 // namespace name
// State Persistence using primitive variables
bool saveGameStateToFile(const char* filename,
                         int playerFloor, int playerRoom,
                         int energy, int time, int score,
                         const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                         const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
                         const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                         const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
   
    ofstream savegame(filename);
    if(!savegame.is_open())
    {cout<<"ERROR: The file could not open."<<endl;
    return 0;
    }
    savegame << playerFloor << endl;
    savegame << playerRoom << endl;
    savegame << energy << endl;
    savegame << time << endl;
    savegame << score << endl;

    savegame << inventoryCount << endl;
    
    if (inventoryCount < 0 || inventoryCount > MAX_INVENTORY_CAPACITY)
    return false;

    for(int i = 0 ; i < inventoryCount ; i++)
    {
        savegame<<inventory[i]<<" "; 
    }
    savegame << emergencyTripsLeft << endl;
    for(int i = 0 ; i < NUM_OBJECTIVES ; i++)
    {
        savegame<<objectives[i]<<" "; 
    }
   

    for(int i = 0 ; i < NUM_FLOORS ; i++)
    {
    
        for(int j = 0 ; j < ROOMS_PER_FLOOR ; j++)
        {
            
            savegame<<entityCounts[i][j]<<" ";

            for(int k = 0 ; k < entityCounts[i][j] ; k++)
            {
                savegame<<roomEntities[i][j][k]<<" ";
            }
        }
    }
  
    savegame.close();

    return true;
}



bool loadGameStateFromFile(const char* filename,
                           int& playerFloor, int& playerRoom,
                           int& energy, int& time, int& score,
                           char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                           bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                           char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                           int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{

        ifstream loadgamestate(filename);
        if(!loadgamestate.is_open())
            {
            cout<<"ERROR: The file could not open."<<endl;
            return 0;
            }

        for (int i = 0 ; i < NUM_FLOORS ; i++)
        {
            for (int j = 0 ; j < ROOMS_PER_FLOOR ; j++)
            {
                for (int k = 0 ; k < MAX_ENTITIES_PER_ROOM ; k++ )
                {
                    roomEntities[i][j][k] = ENT_NONE;
                }
            }
        }
        loadgamestate >> playerFloor ;
        loadgamestate >> playerRoom ;
        loadgamestate >> energy ;
        loadgamestate >> time ;
        loadgamestate >> score ;
        
    loadgamestate >> inventoryCount;
    
    if (inventoryCount < 0 || inventoryCount > MAX_INVENTORY_CAPACITY)
    return false;

    for(int i = 0 ; i < inventoryCount ; i++)
    {
        loadgamestate>>inventory[i]; 
    }
    
    loadgamestate >> emergencyTripsLeft;

    
    for (int i = 0 ; i < NUM_OBJECTIVES ; i++)
    {
        loadgamestate >> objectives[i];
    }


    for(int i = 0 ; i < NUM_FLOORS  ; i++)
    {
        for(int j = 0 ; j < ROOMS_PER_FLOOR  ; j++)
        {
             loadgamestate>>entityCounts[i][j];

             if(entityCounts[i][j]<0 || entityCounts[i][j] > MAX_ENTITIES_PER_ROOM)
             {
                return false;
             }
           
            for(int k = 0 ; k < entityCounts[i][j]; k++)
            {

                loadgamestate>>roomEntities[i][j][k];
                
            }
        }
    }

        if(!loadgamestate)
        {cout<<"NOT READABLE"<<endl;
        return false;
        }
        else
        {
            cout<<"READABLE"<<endl;
        return true; 
        }
    

}

void writeGameSummaryReport(const char* filename,
                            int score, int remainingEnergy, int remainingTime,
                            const bool objectives[NUM_OBJECTIVES], bool victory)
        {   
            ofstream summary(filename);
            if(!summary.is_open())
            {
                cout<<"ERROR: File is not opened"<<endl;
                return true;
            }
            summary << "Score is: "<< score << endl;
            summary <<"Remaining Energy: "<< remainingEnergy << endl;
            summary << "Remaining time "<<remainingTime << endl;
            for (int i = 0 ; i < NUM_OBJECTIVES ; i++)
            {
                if(objectives[i] == true)
                {
                    summary<<i<<": done"<<endl;
                }
                else 
                {
                    summary<<i<<"Not done "<<endl;
                }
            }
            if(objectives[OBJ_MISSION_WON] == true)
            {
                victory = true;
                summary << "Victory";
            }
            else 
            {
                victory = false;
                summary << "Defeat" ;
            }



        }


// File persistence for savegame.txt and game_summary.txt using primitive variables
