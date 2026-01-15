#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>
#define width 80
#define height 21
#define mapsize 401
int wgatex;
int sgatex;
int egatex;
int ngatex;
int wgatey;
int sgatey;
int egatey;
int ngatey;
bool edgeofmap = false;
/*
*Joshua Seeley
*/
void createspace(char terrain[height][width]);
void PathVertical(char terrain[height][width]);
void PathHorizontal(char terrain[height][width]);
void placeBuildings(char terrain[height][width]);
void TallGrass(char terrain[height][width]);
void Clearings(char terrain[height][width]);
void Water(char terrain[height][width]);
void RocksTrees(char terrain[height][width]);
void fillterrain(char terrain[height][width], char choice);
void moveToMap(char terrain[height][width], int currentX, int currentY, char direction);


void createspace(char terrain[height][width]) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            terrain[i][j] = ' ';
        }
    }

    // Set border
    for (int i = 0; i < height; i++) {
        terrain[i][0] = '%';
        terrain[i][width - 1] = '%';
    }
    for (int j = 0; j < width; j++) {
        terrain[0][j] = '%';
        terrain[height - 1][j] = '%';
    }
    
}

void printterrain(char terrain[height][width]) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%c", terrain[i][j]);
        }
        printf("\n");
    }
}

void moveToMap(char terrain[height][width],int currentX, int currentY, char direction) {
    if (direction == 'n') {
        currentY--;
    } else if (direction == 's') {
        currentY++;
    } else if (direction == 'e') {
        currentX++;
    } else if (direction == 'w') {
        currentX--;
    }

    printf("Current Map Coordinates: (%d, %d)\n", currentX, currentY);
    printterrain(terrain);
    if(currentX == 400 || currentY == 400 || currentX == 0 || currentY == 0){
        edgeofmap = true;
    }
}


//Vertical path
void PathVertical(char terrain[height][width]) {
    int rando = rand() % (width - 2) + 1;
    int currentX = rando;
    int beginningY = 0;
 ngatex = currentX;
 ngatey = beginningY;
    while (beginningY <= height - 1) {
        if(edgeofmap){
            break;
        }
        terrain[beginningY][currentX] = '#';
        
        int step;

        if (rand() % 2 == 0) {
            step = 0;
        } else {
            step = rand() % 3 - 1;
        }

        currentX += step;

        if (currentX < 1) {
            currentX = 1;
        } else if (currentX >= width - 1) {
            currentX = width - 2;
        }
    
        beginningY++;
    }
sgatex = currentX;
sgatey = beginningY;

}

void PathHorizontal(char terrain[height][width]) {
    int count = 0;
    int currentY =0;
    if(count < 1){
    int rando = rand() % (height - 2) + 1;
     currentY = rando;
     count++;
    }
    int beginningX = 0;
wgatex = currentY;
wgatey = beginningX;
int count2 = 0;
    while (beginningX <= width - 1) {
        if(edgeofmap){
            break;
        }
        if(count2 < 1){
        terrain[wgatex][beginningX] = '#';
        count2++;
        }
    terrain[currentY][beginningX] = '#';

        int step;

        if (rand() % 2 == 0) {
            step = 0;
        } else {
            step = rand() % 3 - 1;
        }

        currentY += step;

        if (currentY < 1) {
            currentY = 1;
        } else if (currentY >= height - 1) {
            currentY = height - 2;
        }
    
        beginningX++;
       if(count2 == 1){
        terrain[egatex][beginningX] = '#';
         count2++;
       }
    }
    egatex = currentY;
    egatey = beginningX;
}

void placeBuildings(char terrain[height][width]) {
    // pokecenter
    int X, Y;
    X = rand() % (width - 4) + 2;
    Y = rand() % (height - 4) + 2;

    // Ensure the building is placed next to the road but not on it
    while (terrain[Y][X] != '#') {
        X = rand() % (width - 4) + 2;
        Y = rand() % (height - 4) + 2;
    }

    // Adjust the building position to be adjacent to the road
    if (terrain[Y][X] != '#') {
        terrain[Y][X] = 'C';
    } else if (terrain[Y][X + 1] != '#') {
        terrain[Y][X + 1] = 'C';
    } else if (terrain[Y + 1][X] != '#') {
        terrain[Y + 1][X] = 'C';
    } else if (terrain[Y + 1][X + 1] != '#') {
        terrain[Y + 1][X + 1] = 'C';
    }

    // pokemart
    int x, y;

    x = rand() % (width - 4) + 2;
    y = rand() % (height - 4) + 2;

    // Ensure the building is placed next to the road but not on it
    while (terrain[y][x] != '#') {
        x = rand() % (width - 4) + 2;
        y = rand() % (height - 4) + 2;
    }

    // Adjust the building position to be adjacent to the road
    if (terrain[y][x] != '#') {
        terrain[y][x] = 'M';
    } else if (terrain[y][x + 1] != '#') {
        terrain[y][x + 1] = 'M';
    } else if (terrain[y + 1][x] != '#') {
        terrain[y + 1][x] = 'M';
    } else if (terrain[y + 1][x + 1] != '#') {
        terrain[y + 1][x + 1] = 'M';
    }

//finds an open spot to place another 'C' or 'M' next to the previously placed pokemarts and pokecenters
    for(int y = 0; y< height; y++){
      for(int x =0; x< width; x++){
         int count =1;
         if(terrain[y][x] == 'M'){
            if(terrain[y-1][x] != '#' && terrain[y-1][x] != '~' && terrain[y-1][x] != '%' && count < 2){
               terrain[y-1][x] = 'M';
               count++;
            }  
            if(terrain[y][x-1] != '#' && terrain[y][x-1] != '~' && terrain[y][x-1] != '%' && count < 2){
               terrain[y][x-1] = 'M';
               count++;
            }  
            if(terrain[y+1][x] != '#' && terrain[y+1][x] != '~' && terrain[y+1][x] != '%' && count < 2){
               terrain[y+1][x] = 'M';
               count++;
            } 
            if(terrain[y][x+1] != '#' && terrain[y][x+1] != '~' && terrain[y][x+1] != '%' && count < 2){
               terrain[y][x+1] = 'M';
               count++;
            } 
         }
         
      }
      
    }
       for(int y = 0; y< height; y++){
      for(int x =0; x< width; x++){
         int count =1;
         if(terrain[y][x] == 'C'){
            if(terrain[y-1][x] != '#' && terrain[y-1][x] != '~' && terrain[y-1][x] != '%' && count < 2){
               terrain[y-1][x] = 'C';
               count++;
            } 

            if(terrain[y][x-1] != '#' && terrain[y][x-1] != '~' && terrain[y][x-1] != '%' && count < 2){
               terrain[y][x-1] = 'C';
               count++;
            }  
            if(terrain[y+1][x] != '#' && terrain[y+1][x] != '~' && terrain[y+1][x] != '%' && count < 2){
               terrain[y+1][x] = 'C';
               count++;
            } 
 
            if(terrain[y][x+1] != '#' && terrain[y][x+1] != '~' && terrain[y][x+1] != '%' && count < 2){
               terrain[y][x+1] = 'C';
               count++;
            } 
         }
         
      }
      
    }
}
//fills terrain open terrain with choice biome
void fillterrain(char terrain[height][width], char choice) {
    for (int i = 1; i < height - 1; i++) {
        for (int j = 1; j < width - 1; j++) {
            if (terrain[i][j] == ' ') {
                terrain[i][j] = choice;
            }
        }
    }
}

void TallGrass(char terrain[height][width])
{
    int tallGrassterrain[height][width] = {0};

    int numReg = 0;
    while (numReg < 2)
    {
        int centerX = rand() % (width - 2) + 1;
        int centerY = rand() % (height - 2) + 1;

        int radius = rand() % 4 + 3; // Adjust the radius range

        int validRegion = 1;
        for (int x = centerX - radius; x <= centerX + radius; x++)
        {
            for (int y = centerY - radius; y <= centerY + radius; y++)
            {
                if (x >= 0 && x < width && y >= 0 && y < height)
                {
                    double distance = sqrt(pow(x - centerX, 2) + pow(y - centerY, 2)); //Uses Euclidean distance equation to determine if the region is far enough away from a specified region
                    if (distance <= radius && (terrain[y][x] == '#' || tallGrassterrain[y][x] == 1))
                    {
                        validRegion = 0;
                        break;
                    }
                }
            }
            if (validRegion == 0)
            {
                break;
            }
        }

        if (validRegion == 1)
        {
            for (int x = centerX - radius; x <= centerX + radius; x++)
            {
                for (int y = centerY - radius; y <= centerY + radius; y++)
                {
                    if (x >= 0 && x < width && y >= 0 && y < height)
                    {
                        double distance = sqrt(pow(x - centerX, 2) + pow(y - centerY, 2));
                        if (distance <= radius)
                        {
                            tallGrassterrain[y][x] = 1;
                        }
                    }
                }
            }
            numReg++;
        }
    }

    for (int i = 1; i < height - 1; i++)
    {
        for (int j = 1; j < width - 1; j++)
        {
            if (tallGrassterrain[i][j] == 1)
            {
                terrain[i][j] = ':';
            }
        }
    }
}

void Clearings(char terrain[height][width]) {
    int clearingterrain[height][width] = {0};
    int numC = 0;
    while (numC < 2) {
        int rsx = rand() % 5 + 6;
        int rsy = rand() % 5 + 6;

        int rx = rand() % (width - rsx - 2) + 1;
        int ry = rand() % (height - rsy - 2) + 1;

        // Check if the region overlaps with road, tall grass, or existing clearings
        int validRegion = 1;
        for (int x = rx; x < rx + rsx; x++) {
            for (int y = ry; y < ry + rsy; y++) {
                if (terrain[y][x] == ':' || clearingterrain[y][x] == 1 || terrain[y][x] == '#') {
                    validRegion = 0;
                    break;
                }
            }
            if (validRegion == 0) {
                break;
            }
        }

        if (validRegion == 1) {
            for (int x = rx; x < rx + rsx; x++) {
                for (int y = ry; y < ry + rsy; y++) {
                    clearingterrain[y][x] = 1;
                }
            }
            numC++;
        }
    }

    // Fill the original terrain with clearings based on the separate array
    for (int i = 1; i < height - 1; i++) {
        for (int j = 1; j < width - 1; j++) {
            if (clearingterrain[i][j] == 1) {
                terrain[i][j] = '.';
            }
        }
    }
}

void Water(char terrain[height][width])
{
    int waterterrain[height][width] = {0};
    int numWaterRegions = 2; // # of water regions

    while (numWaterRegions > 0)
    {
        int centerX = rand() % (width - 2) + 1;
        int centerY = rand() % (height - 2) + 1;

        int radiusX = rand() % 4 + 3; // Adjust radius range
        int radiusY = rand() % 4 + 3; // Adjustradius range

        int validRegion = 1;
        for (int x = centerX - radiusX; x <= centerX + radiusX; x++)
        {
            for (int y = centerY - radiusY; y <= centerY + radiusY; y++)
            {
                if (x >= 0 && x < width && y >= 0 && y < height)
                {
                    double distanceX = abs(x - centerX);
                    double distanceY = abs(y - centerY);

                    if ((distanceX <= radiusX && distanceY <= radiusY) && (terrain[y][x] == '#' || terrain[y][x] == ':' || terrain[y][x] == '.' || waterterrain[y][x] == 1))
                    {
                        validRegion = 0;
                        break;
                    }
                }
            }
            if (validRegion == 0)
            {
                break;
            }
        }

        if (validRegion == 1)
        {
            for (int x = centerX - radiusX; x <= centerX + radiusX; x++)
            {
                for (int y = centerY - radiusY; y <= centerY + radiusY; y++)
                {
                    if (x >= 0 && x < width && y >= 0 && y < height)
                    {
                        double distanceX = abs(x - centerX);
                        double distanceY = abs(y - centerY);

                        if (distanceX <= radiusX && distanceY <= radiusY)
                        {
                            waterterrain[y][x] = 1;
                        }
                    }
                }
            }
            numWaterRegions--;
        }
    }

    for (int i = 1; i < height - 1; i++)
    {
        for (int j = 1; j < width - 1; j++)
        {
            if (waterterrain[i][j] == 1)
            {
                terrain[i][j] = '~';
            }
        }
    }
}

//Puts randomized rocks and trees and many locations around map to populate the map more.
void RocksTrees(char terrain[height][width]) {
    for (int i = 0; i < 50; i++) {
        int rcoordvertical, rcoordhorizontal;

        do {
            rcoordvertical = rand() % (width - 2) + 1;
            rcoordhorizontal = rand() % (height - 2) + 1;
        } while (terrain[rcoordhorizontal][rcoordvertical] != ' ');

        terrain[rcoordhorizontal][rcoordvertical] = '%';
    }

    for (int i = 0; i < 50; i++) {
        int tcoordvertical, tcoordhorizontal;

        do {
            tcoordvertical = rand() % (width - 2) + 1;
            tcoordhorizontal = rand() % (height - 2) + 1;
        } while (terrain[tcoordhorizontal][tcoordvertical] != ' ');

        terrain[tcoordhorizontal][tcoordvertical] = '^';
    }
}
//Main function calling to all the functions
int main() {
    // Allocate memory for maps
    char ****allMaps = malloc(mapsize * sizeof(char ***)); //pointer for allocation of maps and the sigle maps
    for (int i = 0; i < mapsize; i++) {
        allMaps[i] = malloc(mapsize * sizeof(char **));
        for (int j = 0; j < mapsize; j++) {
            allMaps[i][j] = malloc(height * sizeof(char *));
            for (int k = 0; k < height; k++) {
                allMaps[i][j][k] = malloc(width * sizeof(char));
            }
        }
    }
   int previousMapConnectX = -1;
    int previousMapConnectY = -1;
    // Initialize visited array
    int visited[mapsize][mapsize] = {0};

    // Initialize current position
    int currentX = 200;
    int currentY = 200;

   createspace(allMaps[currentX][currentY]);
      
                    PathVertical(allMaps[currentX][currentY]);
                    PathHorizontal(allMaps[currentX][currentY]);
             
    placeBuildings(allMaps[currentX][currentY]);
    TallGrass(allMaps[currentX][currentY]);
    Clearings(allMaps[currentX][currentY]);
    Water(allMaps[currentX][currentY]);
    RocksTrees(allMaps[currentX][currentY]);

    fillterrain(allMaps[currentX][currentY], '.');

    visited[currentX][currentY] = 1;

    // Move to and display the initial map with starting position
    moveToMap(allMaps[currentX][currentY], currentX, currentY, ' ');


    // User loop
    char command;

    do {
        printf("Enter command (n/s/e/w/f/q): ");
        scanf(" %c", &command);

        int newX = currentX;
        int newY = currentY;

        switch (command) {
            case 'n':
                newY--;
                break;
            case 's':
                newY++;
                break;
            case 'e':
                newX++;
                break;
            case 'w':
                newX--;
                break;
            case 'f':
            previousMapConnectX = currentX;
                previousMapConnectY = currentY;
                printf("Enter destination coordinates x y): ");
                scanf("%d %d", &newX, &newY);
                break;
            case 'q':
                printf("Quitting the game.\n");
                break;
            default:
                printf("Invalid command. Try again.\n");
                continue;  // Restart the loop for an invalid command
        }

        if (newX >= 0 && newX < mapsize && newY >= 0 && newY < mapsize) {
            currentX = newX;
            currentY = newY;


            if (!visited[currentX][currentY]) {
                createspace(allMaps[currentX][currentY]);
            
                    PathVertical(allMaps[currentX][currentY]);
                    PathHorizontal(allMaps[currentX][currentY]);
                
                placeBuildings(allMaps[currentX][currentY]);
                TallGrass(allMaps[currentX][currentY]);
                Clearings(allMaps[currentX][currentY]);
                Water(allMaps[currentX][currentY]);
                RocksTrees(allMaps[currentX][currentY]);

                fillterrain(allMaps[currentX][currentY], '.');
                visited[currentX][currentY] = 1;
            }

            // Move to and display the new map with updated coordinates
            moveToMap(allMaps[currentX][currentY], currentX, currentY, ' ');

        } else {
            printf("Invalid move. Out of bounds.\n");
        }
    } while (command != 'q');


    // Free allocated memory
    for (int i = 0; i < mapsize; i++) {
        for (int j = 0; j < mapsize; j++) {
            for (int k = 0; k < height; k++) {
                free(allMaps[i][j][k]);
            }
            free(allMaps[i][j]);
        }
        free(allMaps[i]);
    }
    free(allMaps);

    return 0;
}