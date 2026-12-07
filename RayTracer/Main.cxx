


//windowing and pixel manipulation using SDL3

/* 
TODO: 

add checks and balances and error corrections

read and cleanup the code
	
	


*/

#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>



#include "Settings.cxx"

#include "RayTracer.cxx"

uint32_t framebuffer [WIDTH * HEIGHT];





#include "pixels.cxx"




int main(void) {
		
SDL_Window *window;
SDL_Renderer *renderer;
SDL_Texture *texture;
SDL_Event event;



SDL_Init(SDL_INIT_VIDEO);	


window=SDL_CreateWindow("SDL_Framebuffer", WIDTH * window_scale ,HEIGHT* window_scale ,0);

renderer=SDL_CreateRenderer(window,NULL);


SDL_SetRenderLogicalPresentation(renderer, WIDTH, HEIGHT,
                                 SDL_LOGICAL_PRESENTATION_LETTERBOX);


texture = SDL_CreateTexture(renderer,SDL_PIXELFORMAT_XRGB8888,SDL_TEXTUREACCESS_STREAMING,WIDTH,HEIGHT);

SDL_SetTextureScaleMode(texture,SDL_SCALEMODE_NEAREST);



uint8_t isRunning = true;
while (isRunning){
	
	


while (SDL_PollEvent(&event)){
if (event.type == SDL_EVENT_QUIT){
	isRunning = false;}}
	


			
/* here we do pixel manipulation*/
//important
/* THIS IS THE HEART OF THE PROGRAM*/


RayTracermain();



//end of renderer
	

SDL_UpdateTexture (texture , NULL,framebuffer , WIDTH * sizeof(uint32_t)); 	
	

SDL_RenderClear(renderer);
SDL_RenderTexture(renderer,texture,NULL,NULL);
SDL_RenderPresent(renderer);



}

SDL_DestroyTexture (texture) ;
SDL_DestroyRenderer(renderer);
SDL_DestroyWindow(window);
SDL_Quit();


return EXIT_SUCCESS;
	
}