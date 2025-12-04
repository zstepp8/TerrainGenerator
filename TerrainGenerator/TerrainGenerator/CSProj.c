#include "PerlinNoiseAlg.c"
#include <stdlib.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#define XSIZE 800
#define YSIZE 600

#define HEIGHT 600
#define WIDTH 800

#define OCEANLEVEL .5 // maximum height it will declare ocean at
#define BEACHSIZE 1 // size of beaches
#define SEED 500 // changes seed
#define STRETCH 70 // zooms in and out
#define OCTAVES 3 // changes number of times perlin is looped through
#define PERSISTENCE .5 // this is multiplied by amplitude to reduce it
#define LACUNARITY 2 // this is multiplied by frequency to increase it
#define AMPLITUDEBASEVALUE 40 // the base value for amplitude
#define FREQUENCYBASEVALUE 1 // the base value for frequency


#define warmoceanpath "warm_ocean.png"
#define forestpath "forest.png"
#define mountainpath "mountain.png"
#define swamppath "swamp.png"
#define oceanpath "ocean.png"
#define Desertpath "plains.png"
#define coldoceanpath "cold_ocean.png"


/*
* BIOME LIST
* WARM OCEAN
* FOREST
* MOUNTAIN
* SWAMP
* OCEAN
* Desert
* COLD OCEAN
*/

int main(int argC, char* argV[])
{
    
    float **height;
    float **humidity;
    float **heat;
    
    //ADJUSTABLE
    float amplitude = AMPLITUDEBASEVALUE;
    float frequency = FREQUENCYBASEVALUE;
    
    
    int **map;
    float numBiomes = 7;
    char biomeList[8][20] = {"WARM OCEAN", "FOREST", "MOUNTAIN", "SWAMP", "OCEAN", "BEACH", "COLD OCEAN"};

    height = (float**)malloc(XSIZE * sizeof(float*));
    heat = (float**)malloc(XSIZE * sizeof(float*));
    humidity = (float**)malloc(XSIZE * sizeof(float*));
    map = (int**)malloc(XSIZE * sizeof(int*));

    int memAllocatorCounter;
    for (memAllocatorCounter = 0; memAllocatorCounter < XSIZE; memAllocatorCounter++)
    {
        height[memAllocatorCounter] = (float*)malloc(YSIZE * sizeof(float));
        heat[memAllocatorCounter] = (float*)malloc(YSIZE * sizeof(float));
        humidity[memAllocatorCounter] = (float*)malloc(YSIZE * sizeof(float));

        map[memAllocatorCounter] = (int*)malloc(YSIZE * sizeof(int));


    }
    
    

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
		printf("Error SDL2 Initialization : %s\n",SDL_GetError());
		return 1;
    }
    else
    {
    	printf("Video Init Success\n");
    }
    
    SDL_Window *window = SDL_CreateWindow("Generate Terrain", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, XSIZE, YSIZE, SDL_WINDOW_OPENGL);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    SDL_Texture *WarmOceanImage = SDL_CreateTextureFromSurface(renderer, IMG_Load(warmoceanpath));
    SDL_Texture *ForestImage = SDL_CreateTextureFromSurface(renderer, IMG_Load(forestpath));
    SDL_Texture *MountainImage = SDL_CreateTextureFromSurface(renderer, IMG_Load(mountainpath));
    SDL_Texture *SwampImage = SDL_CreateTextureFromSurface(renderer, IMG_Load(swamppath));
    SDL_Texture *OceanImage = SDL_CreateTextureFromSurface(renderer, IMG_Load(oceanpath));
    SDL_Texture *DesertImage = SDL_CreateTextureFromSurface(renderer, IMG_Load(Desertpath));
    SDL_Texture *ColdOceanImage = SDL_CreateTextureFromSurface(renderer, IMG_Load(coldoceanpath));

    
    


    int l, m;
    //height generation
    for (l = 1; l <= XSIZE; l++)
    {
        for (m = 1; m <= YSIZE; m++)
        {
        	float value = 0;
        	for(int a = 0; a < OCTAVES; a++)
        	{
        		
            	value += amplitude * perlin((((float)l+SEED+a) / STRETCH)*frequency, (((float)m+SEED+a) / STRETCH)*frequency) / 2 + .5;
            	amplitude *= PERSISTENCE;
            	frequency *= LACUNARITY;
            	
            }
            height[l-1][m-1] = value;
            amplitude = AMPLITUDEBASEVALUE;
            frequency = FREQUENCYBASEVALUE;
            
        }
        
    }

    //humidity generation
    for (l = 1; l <= XSIZE; l++)
    {
        for (m = 1; m <= YSIZE; m++)
        {
            
            float value = 0;
        	for(int a = 0; a < OCTAVES; a++)
        	{
        		
            	value += amplitude * perlin((((float)l+SEED+XSIZE+a) / STRETCH)*frequency, (((float)m+SEED+YSIZE+a) / STRETCH)*frequency) / 2 + .5;
            	amplitude *= PERSISTENCE;
            	frequency *= LACUNARITY;
            }
            heat[l-1][m-1] = value;
            amplitude = AMPLITUDEBASEVALUE;
            frequency = FREQUENCYBASEVALUE;
        }
    }

    //heat generation
    for (l = 1; l <= XSIZE; l++)
    {
        for (m = 1; m <= YSIZE; m++)
        {
            float value = 0;
        	for(int a = 0; a < OCTAVES; a++)
        	{
        		
            	value += amplitude * perlin((((float)l+SEED+a+XSIZE*2) / STRETCH)*frequency, (((float)m+SEED+a+YSIZE*2) / STRETCH)*frequency) / 2 + .5;
            	amplitude *= PERSISTENCE;
            	frequency *= LACUNARITY;
            }
            humidity[l-1][m-1] = value;
            amplitude = AMPLITUDEBASEVALUE;
            frequency = FREQUENCYBASEVALUE;
        }
    }

    //mapping
    int x, y;
    for (x = 0; x < XSIZE; x++)
    {
        for (y = 0; y < YSIZE; y++)
        {
            //short stuff
            if (height[x][y] <= OCEANLEVEL)
            {
            	map[x][y] = 4;
                /*//cold stuff
                if (heat[x][y] <= 1.0 / 2.0)
                {
                    //dry stuff
                    if (humidity[x][y] <= 1.0 / 2.0)
                    {
                        //OCEAN
                        map[x][y] = 4;
                    }
                    //wet stuff
                    else
                    {
                        //COLD OCEAN
                        map[x][y] = 4;
                    }
                }
                //hot stuff
                else
                {
                    //dry stuff
                    if (humidity[x][y] <= 1.0 / 2.0)
                    {
                        //WARM OCEAN
                        map[x][y] = 4;
                    }
                    //wet stuff
                    else
                    {
                        //OCEAN
                        map[x][y] = 4;
                    }
                }*/
            }
            //BEACH
            else if(height[x][y] <= OCEANLEVEL + BEACHSIZE && height[x][y] > OCEANLEVEL)
            {
            	map[x][y] = 5;
            }
            else
            {
                //cold stuff
                if (heat[x][y] <= 1.0 / 2.0)
                {
                    //dry stuff
                    if (humidity[x][y] <= 1.0 / 2.0)
                    {
                        //MOUNTAIN
                        map[x][y] = 2;
                    }
                    //wet stuff
                    else
                    {
                        //FOREST
                        map[x][y] = 1;
                    }
                }
                //hot stuff
                else
                {
                    //dry stuff
                    if (humidity[x][y] <= 1.0 / 2.0)
                    {
                        //PLAINS
                        map[x][y] = 1;
                    }
                    //wet stuff
                    else
                    {
                        //SWAMP
                        map[x][y] = 3;
                    }
                }
            }
        }
    }
    

    
    int done = 0;
    SDL_Event e;

    while (done == 0)
    {
    	int i;
    	
    	while(SDL_PollEvent(&e))
    	{
    		//printf("%d\n", e.type);
    		if(e.type == SDL_QUIT)
    		{
    			done = 1;
    			
    		}
    	}
    	SDL_RenderClear(renderer);
    	int j, k;
    	for(j = 0; j < XSIZE; j++)
    	{
    		for(k = 0; k < YSIZE; k++)
    		{
    			SDL_Rect dest;
    			dest.x = j;
    			dest.y = k;
    			dest.w = 1;
    			dest.h = 1;
    			
    			
    			if(map[j][k] == 0) // WARM OCEAN
    			{
    				SDL_RenderCopy(renderer, WarmOceanImage, NULL, &dest);
    			}
    			else if(map[j][k] == 1) // FOREST
    			{
    				SDL_RenderCopy(renderer, ForestImage, NULL, &dest);
    			}
    			else if(map[j][k] == 2) // MOUNTAIN
    			{
    				SDL_RenderCopy(renderer, MountainImage, NULL, &dest);
    			}
    			else if(map[j][k] == 3) // SWAMP
    			{
    				SDL_RenderCopy(renderer, SwampImage, NULL, &dest);
    			}
    			else if(map[j][k] == 4) // OCEAN
    			{
    				SDL_RenderCopy(renderer, OceanImage, NULL, &dest);
    			}
    			else if(map[j][k] == 5) // Desert
    			{
    				SDL_RenderCopy(renderer, DesertImage, NULL, &dest);
    			}
    			else if(map[j][k] == 6) // COLD OCEAN
    			{
    				SDL_RenderCopy(renderer, ColdOceanImage, NULL, &dest);
    			}

    			
    		}
    	}
    	
    	
		SDL_RenderPresent(renderer);
    }
  

    return 0;
}
