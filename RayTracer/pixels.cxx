


unsigned long RGB(int R , int G , int B)
{   
return ((R & 0xff) << 16) + ((G & 0xff) << 8) + (B & 0xff);
}




void put_pixel(int x ,  int y , color C) {framebuffer[WIDTH *((HEIGHT/2)-y) + ((WIDTH/2)+x)  ] = RGB(C.r,C.g,C.b);}