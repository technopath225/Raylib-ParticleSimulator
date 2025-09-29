/*******************************************************************************************
*
*   raylib [core] example - Basic window
*
*   Welcome to raylib!
*
*   To test examples, just press F6 and execute 'raylib_compile_execute' script
*   Note that compiled executable is placed in the same folder as .c file
*
*   To test the examples on Web, press F6 and execute 'raylib_compile_execute_web' script
*   Web version of the program is generated in the same folder as .c file
*
*   You can find all basic examples on C:\raylib\raylib\examples folder or
*   raylib official webpage: www.raylib.com
*
*   Enjoy using raylib. :)
*
*   Example originally created with raylib 1.0, last time updated with raylib 1.0
*
*   Example licensed under an unmodified zlib/libpng license, which is an OSI-certified,
*   BSD-like license that allows static linking with closed source software
*
*   Copyright (c) 2013-2024 Ramon Santamaria (@raysan5)
*
********************************************************************************************/

#include "raylib.h"
#include <iostream>
//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------

const int screenWidth = 1080;
    const int screenHeight = 720;
int RGBNormalise(int a){
    if(a > 254){
        return 255;
    }
    return a;
}



float NegativeNormalise(float a){
    
    if(a < 0){
        return 0;
    }
    return a;
    
}

struct Particle{
    Vector2 pos = {100,100};
    Vector2 size = {5,5};
    bool isAlive = true; // PARTICLE, IS REUSED IF TRUE
    int lifeTime = 70;
    int lifeCount = 0;
    Color color =   {240, 180, 0,150}; // INITIAL COLOR
    Color color2 = {254,254,254,150}; // FINAL COLOR, AFFECTED BY BLEND FACTOR
  
   Color color3 = color2;
    long double opacityFactor = 0.0000001; // HOW QUICK THE PARTICLE DISSAPEAR, HIGHER = VERY QUICK
    float blendFactor = 0.000001; // HOW SOON TO TURN INTO COLOR2, LOWER = GRAUAL AND HIGHER IS IMMEDIATE
    
    
    public:
    
    void DrawParticle(){
        DrawRectangle(pos.x,pos.y,size.x,size.y, color);
    }
    
    void DrawParticleIncrement(){
        
        DrawRectangle(pos.x,pos.y,size.x,size.y, color2);
       // color2.r = NegativeNormalise( color2.r - (lifeCount * blendFactor));
        color2.g = NegativeNormalise( color2.g - (lifeCount * blendFactor));
        color2.b = NegativeNormalise( color2.b - (lifeCount * blendFactor));
        color2.a = NegativeNormalise(color2.a - lifeCount * opacityFactor );

    
        lifeCount++;
    }
    
    void LifeTimeSaturat(){
        
        color.r = lifeCount;
        
    }
    
    void SetPos(Vector2 aPos){
        pos = aPos;
    }
    
    void SetSize(Vector2 aSize){
        size = aSize;
    }
    
    void operator++(){
        lifeCount++;
    }
    
    Vector2 GetPos(){
        return pos;
    }
    
    void Reset(){
        lifeCount = 0;
        isAlive = true;
        color2 = color;
        
    }
    
    void Kill(){
        isAlive = false;
        
    }
    
    void IncreLifeCount(){
        lifeCount++;
    }
    
    void SetLifeTime(int aLifeTime){
        lifeTime = aLifeTime;
    }
    
    bool IsAlive(){
        
        return isAlive;
    }
    
    bool IsNowAlive(){
        if(lifeCount > lifeTime){
            isAlive = false;
        }
        return isAlive;
    }
    
    
};



class ParticleSystem{
    
    int numbParticles = 20000;
    Vector2 force = {20,-80}; // FORCE APPLIED TO PARTICLE X,Y
    Particle *particles;//[numbParticles];
    Vector2 origin = {400,400};
    Vector2 calc = {0,0};
    
    Vector2 scatter = {60,60}; // HOW THE PARTICLES SCARTER FROM SPAWN POINT 
    int indx = 0;
    float flow = 0.01; // RATE OF THE SIMULATION,, AFFECTS SCATTER
    Vector2 forcePullPoint = force; // WIP
    Vector2 lifetimeRange = { 5,500}; // HOW LONG UNTIL A PARTICLE IS REUSED MIN , MAX
    
    public:
    
    ~ParticleSystem(){
        delete particles;
    }
    
    ParticleSystem(Vector2 aOrigin){
        
        particles = new Particle[numbParticles];
        for(int k = 0; k < numbParticles; k++){
            
            particles[k].SetPos(aOrigin);
        }
    }
    
    ParticleSystem(){
        particles = new Particle[numbParticles];
        for(int k = 0; k < numbParticles; k++){
            
            particles[k].SetPos(origin);
        }
    }
    void SetNumbParticles(int numb){
        
        Resize(numb);
    }
    
    void DrawParticles(){
        for(int k = 0; k < numbParticles; k++){
            
            particles[k].DrawParticle();
        } 
    }
    
    void Resize(int numb){
        delete particles;
        numbParticles = numb;
        
        particles = new Particle[numb];
        
    }
    
    void Simulate(){
        
        
        for(int k = 0; k < numbParticles; k++){
            
            calc = particles[k].GetPos();
            calc.x += GetRandomValue(-2,2) + force.x;
            calc.y += GetRandomValue(-2,2) + force.y;
            
            particles[k].SetPos(calc);
        } 
        
    }
    
    void IndexDrawParticles(){
            
            particles[indx].DrawParticleIncrement();
       
    }
    
    void IndexSimulate(){
        
            calc = particles[indx].GetPos();
            calc.x += (GetRandomValue(-scatter.x,scatter.x) + force.x) * flow;
            calc.y += (GetRandomValue(-scatter.y,scatter.y) + force.y) * flow;
            
            particles[indx].SetPos(calc);
         
        
    }
    
    void Manage(){
        for(indx = 0; indx < numbParticles; indx++){
        if(particles[indx].IsNowAlive()){
            IndexSimulate();
            IndexDrawParticles();
            particles[indx].IncreLifeCount();
            
        }else{
            
            particles[indx].SetPos(origin);
            particles[indx].Reset();
            particles[indx].SetLifeTime(GetRandomValue(lifetimeRange.x, lifetimeRange.y));
            
        }
        
        }
        
        
        
        //indx = 0;
    }
    
    void SetOrigin(Vector2 aOrigin){
        origin = aOrigin;
    }
    
    void DrawNumbParticles(){
        std::string temp = "Number od Particles :: " + std::to_string(numbParticles);
        DrawText(temp.c_str(),50,50,50,WHITE);
        
    }
    int GetNumbParticles(){
        return numbParticles;
    }
    
    void ForcePull(Vector2 point){
        
        
        
    }
};





class UIBlock{
    
    
    Color color1 = GRAY;
    Vector2 mousePos = {0,0};
    Rectangle box = {screenWidth - 250,20,50,50};
    Rectangle editBox = {box.x, box.y, box.width, 20}; 
    std::string text = "ADD";
    Vector2 calc = {0,0};
    bool isMoved = true;
    bool isResizable = true;
    Vector2 *pMousePos = nullptr;
    public:
    
    void DrawUIBox(){
        DrawRectangleRec(box,color1);
        DrawRectangleRec(editBox,YELLOW);
        DrawText(text.c_str(), box.x + box.width * 0.1, box.y + box.height * 0.5, 20, YELLOW);
        
    }
    
    bool IsMouseOnElement(Vector2 aMousePos){
        
        if(aMousePos.x > box.x   && aMousePos.y > box.y && aMousePos.x < box.x + box.width && aMousePos.y < box.y + box.height){
            
             
            color1 = WHITE;
            return true;
        }
        color1 = GRAY;
        return false;
    }
    
    void LightMouseOnElement(Vector2 aMousePos){ 
        
        if(aMousePos.x > box.x   && aMousePos.y > box.y && aMousePos.x < box.x + box.width && aMousePos.y < box.y + box.height){
            
            
            color1 = WHITE;
           
        }else{
        color1 = GRAY;
        }
    }
    
    void LinkMousePointer(Vector2 &mousePos){
        
        
        pMousePos = &mousePos;
        
    }
    
};

struct Slider{
  

  
};

class UI{
    int numbWindow = 1;
    UIBlock *window = nullptr;
    Vector2 *mousePos = nullptr;
    ~UI(){
        delete window;
    }
    
    
    UI(){
        
        window = new UIBlock[numbWindow];
        
        
    }
    
    void LinkMousePos(Vector2 &aMousePos){
        
        mousePos = &aMousePos;
        
        for(int i = 0; i < numbWindow; i++){
            
            window[i].LinkMousePointer(aMousePos);
            
    }}

    
};


int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    

    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");

    SetTargetFPS(100);               // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------
    
    ParticleSystem particles;
    UIBlock block;
    Vector2 mousePos = {0,0};
    bool isOnElement = false;
    // Main game loop
    int numb = particles.GetNumbParticles();
    Camera2D mCamera = { 0 };
    mCamera.target = { screenWidth / 2, screenHeight / 2 };
        mCamera.offset = { screenWidth / 2, screenHeight / 2 };
        mCamera.rotation = 0.0f;
        mCamera.zoom = 1.0f;
        float dampMouseZoom = 0.1;
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        
        mousePos = GetMousePosition();
        isOnElement = block.IsMouseOnElement(mousePos);
        if(!isOnElement && IsMouseButtonDown(MOUSE_BUTTON_LEFT) ){
            particles.SetOrigin(mousePos);
            
        }else if(isOnElement && IsMouseButtonDown(MOUSE_BUTTON_LEFT) ){
            numb+= 50;
            particles.SetNumbParticles(numb);
        }
        
        
        mCamera.zoom -= GetMouseWheelMove() * dampMouseZoom;
        BeginDrawing();
        BeginMode2D(mCamera);
            ClearBackground(BLACK);
            particles.Manage();
            block.DrawUIBox();
            particles.DrawNumbParticles();
            DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);
        EndMode2D();
        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}