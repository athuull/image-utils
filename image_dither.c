c #include <stdio.h>
 #include <stdlib.h>
 #include <SDL2/SDL.h>


 int main() {
    FILE *in = stdin;
    char *pthrowaway = calloc(1000, sizeof(char)); 
    // Read first line (specifier P3 OR P6 - ignore here)
    fgets(pthrowaway , 1000 , in);
    // Read second line (comment)
    fgets(pthrowaway, 1000, in);
    



    // Read third line (dimensions : width and height)
    char *pdimensions = calloc(1000, sizeof(char)) ;
    fgets(pdimensions, 1000 , in); 
    
    int width = -1;
    int height = -1;
    sscanf(pdimensions , "%d %d\n", &width , &height);
    printf("Width = %d , Height. = %d" , width , height);

    free(pdimensions);
    
    // Read fourth line (max color value - ignore it)
     
    fgets(pthrowaway, 1000 , in);
    free(pthrowaway);
    

 

   SDL_Window *window=  SDL_CreateWindow("Image Viewer", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED , width , height, 0);
   SDL_Surface *surface = SDL_GetWindowSurface(window);
   

   // To clear the buffer
   SDL_FillRect(surface, NULL, 0X000000);

   // Defines each pixel
   SDL_Rect pixel = (SDL_Rect) {0, 0, 1 ,1}; 
   Uint32 color = 0;

 
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {

      Uint8 r = getchar();
      Uint8 g = getchar();
      Uint8 b = getchar();

// Convert to grayscale
float gray = 0.299f*r + 0.587f*g + 0.114f*b;

static const int bayer4[4][4] = {
    { 0,  8,  2, 10},
    {12,  4, 14,  6},
    { 3, 11,  1,  9},
    {15,  7, 13,  5}
};

// --- THRESHOLD INTENSITY CONTROL ---
float threshold_strength = 0.7f;  // adjust 0.0–2.0

int raw = bayer4[y & 3][x & 3];  
float threshold = raw * 16 * threshold_strength;

if (threshold < 0) threshold = 0;
if (threshold > 255) threshold = 255;

// Compare grayscale to threshold
Uint8 out = (gray > threshold) ? 255 : 0;

// Output pixel
color = SDL_MapRGB(surface->format, out, out, out);
pixel.x = x;
pixel.y = y;
SDL_FillRect(surface, &pixel, color);

    }
}

    

 
   int is_running = 1 ;

   SDL_Event event; 
   while(is_running) {
 

    while(SDL_PollEvent(&event)) {

        if(event.type == SDL_QUIT) {
            is_running = 0;
        }

    }
    
    
    

    SDL_UpdateWindowSurface(window);
   }
 }