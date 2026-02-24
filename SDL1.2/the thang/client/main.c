// CLIENT CODE
#include <stdio.h>
#include <stdlib.h>
#include <enet/enet.h>
#include "SDL/SDL.h"
#include "SDL/SDL_opengl.h"  // don't fucking ask me why but SDL/ *NEEDS* to be specified even tho I didn't find that folder anywhere
#include "SDL/SDL_video.h"   // just don't touch the code. if you touch the defuser I'm breaking your fingers. do not touch the defuser
#include <GL/gl.h>
#include <GL/glu.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "math.h"

#define true 1
#define false 0

char OWN_ID[1];
int ID_VERIFY_TIMER;

typedef struct playerData {
	char username[20];
	GLdouble x;
	GLdouble y;
	GLdouble z;
	GLdouble targetX;
	GLdouble targetY;
	GLdouble targetZ;
} playerData;

playerData PLAYER_LIST[10];


typedef struct hitBox {
	GLdouble MinX;
	GLdouble MinY;
	GLdouble MinZ;
	GLdouble MaxX;
	GLdouble MaxY;
	GLdouble MaxZ;
} hitBox;


hitBox firstEverHitbox;


// returns an int 1 or 0 from whether a position is inside a hitBox
int checkHitboxCollisionCoords(GLdouble posX, GLdouble posY, GLdouble posZ, hitBox hitbox) {
    if(posX < hitbox.MaxX && posX > hitbox.MinX  && posY < hitbox.MaxY && posY > hitbox.MinY && posZ < hitbox.MaxZ && posZ > hitbox.MinZ)
    { return 1; }
    else
    { return 0; }
}


// limited range, only the hits the box in the center of the world
// doesn't fucking work for some reason :/
// works now yahoo
void shoot(GLdouble posX, GLdouble posY, GLdouble posZ, GLdouble TargetX, GLdouble TargetY, GLdouble TargetZ) {
    GLdouble tempPosX = posX;
    GLdouble tempPosY = posY;
    GLdouble tempPosZ = posZ;
    printf("\nFiring . . .");
    for (float i = 0.0f; i < 5.0f; i += 0.1f) {
        if(checkHitboxCollisionCoords(tempPosX, tempPosY, tempPosZ, firstEverHitbox) == 1)
        { printf("\nHIT"); break; }
        else
        {
            tempPosX += TargetX;
            tempPosY += TargetY;
            tempPosZ += TargetZ;
        }
    }
}



// returns the array id of the null terminator
int findStrNullTerminator(const char* input) {
	for(int i = 0; input[i] != '\0'; i++){
		if(input[i] == '\0') { return i; }
	}
 }





static int CLIENT_ID = -1; // This will keep track of our client's id.


SDL_Surface *SDL_SetVideoMode(int width, int height, int bpp, Uint32 flags);

static GLboolean should_rotate = GL_TRUE;
/* Color depth in bits of our window. */
int bpp = 0;
/* Flags we will pass into SDL_SetVideoMode. */
int flags = 0;

const SDL_VideoInfo* info = NULL;

GLdouble playerX = 0;
GLdouble playerY = 0;
GLdouble playerZ = -5;

GLdouble targetX = 0.1; // where you're looking, relative to your position
GLdouble targetY = 0;
GLdouble targetZ = 0.1;






void ParseData(char* data) // RIPPED RIGHT OFF https://github.com/usergames-net/basic-enet-tutorial-series/blob/main/basic-enet-tutorial-series-part2-chatapp.md
{
	// Will store the data type (e.g. 1, 2, etc)
	int data_type;

	// Will store the id of the client that is sending the data
	char id[1];

	// Get first two numbers from the data (data_type and id) and put them in their respective variables
	sscanf(data,"%d|%c", &data_type, &id);

	// Switch between the different data_types
	switch(data_type)
	{
		case 1: // data is our ID.
			OWN_ID[0] = id[0]; // Set our id to the received id.
			printf("OWN_ID: %i!\n", id[0]);
			break;

		case 2: // data is other players' positions
		{
			char* message;
			char username[20];
			GLdouble tempX;
            char* tempXchar;
			GLdouble tempY;
            char* tempYchar;
			GLdouble tempZ;
            char* tempZchar;
			sscanf(data,"%d|%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c|%s", &data_type, &username[0], &username[1], &username[2], &username[3], &username[4], &username[5], &username[6], &username[7], &username[8], &username[9], &username[10], &username[11], &username[12], &username[13], &username[14], &username[15], &username[16], &username[17], &username[18], &message);
            printf("%s", username);
            printf("%c", username[20]);
            
			for (int i = 0, foundOne = 0; i < 9; i++)
			{
				if (PLAYER_LIST[i].username == username && foundOne == 0) {
					printf("FUCKNHELØL MATE");
					sscanf(message, "%s,%s,%s", tempXchar, tempYchar, tempZchar);
                    tempX = *tempXchar;
                    tempY = *tempYchar;
                    tempZ = *tempZchar;
                    printf("coords: %d, %d, %d\n", tempX, tempY, tempZ);
					memcpy(&PLAYER_LIST[i].x, &tempX, sizeof(PLAYER_LIST[i].x));

                    printf("\nX: %d\n", &PLAYER_LIST[i].x);

					memcpy(&PLAYER_LIST[i].y, &tempY, sizeof(PLAYER_LIST[i].y));
					memcpy(&PLAYER_LIST[i].z, &tempZ, sizeof(PLAYER_LIST[i].z));
					foundOne = 1;
				}
				if (PLAYER_LIST[i].username == NULL && foundOne == 2) {
                    printf("the second one is getting triggered apparently");
					sscanf(message, "%d,%d,%d", tempX, tempY, tempZ);
                    printf("coords: %d, %d, %d\n", tempX, tempY, tempZ);
					memcpy(&PLAYER_LIST[i].x, &tempX, sizeof(PLAYER_LIST[i].x));
					memcpy(&PLAYER_LIST[i].y, &tempY, sizeof(PLAYER_LIST[i].y));
					memcpy(&PLAYER_LIST[i].z, &tempZ, sizeof(PLAYER_LIST[i].z));
					memcpy(PLAYER_LIST[i].username, username, sizeof(PLAYER_LIST[i].username));
					foundOne = 1;
				}
				if(i == 9 && foundOne == 0) { foundOne = 2; i = 0; }
			}
			for (int i = 0; i < 9; i++)
			{
					printf("\nUsername: %s, Position: %d, %d, %d", PLAYER_LIST[i].username, PLAYER_LIST[i].x, PLAYER_LIST[i].y, PLAYER_LIST[i].z);
			}
		break;
		default:
		break;
		}
	}
}










void send_packet(const char* data,   size_t s,   ENetPeer* to)
{
	ENetPacket* packet = enet_packet_create(data, s+1, ENET_PACKET_FLAG_RELIABLE); // that last value will probably make the game too slow with its inputs bc it always makes sure packets got through by waiting for a response (not good) (not UDP)

	//the second parameter is the channel id
	enet_peer_send(to, 0, packet);

}



/*void* msg_loop(ENetHost* client)
{
    while (true) 
    {
        ENetEvent event;
        while(enet_host_service(client, &event, 1000) > 0)
    }
}*/




static void quit_sdl( int code )
{
    /*
     * Quit SDL so we can release the fullscreen
     * mode and restore the previous video settings,
     * etc.
     */
    SDL_Quit( );

    /* Exit program. */
    exit( code );
}








static void draw_screen( void )
{
    /* Our angle of rotation. */
    static float angle = 0.0f;

    /*
     * EXERCISE:
     * Replace this awful mess with vertex
     * arrays and a call to glDrawElements.
     *
     * EXERCISE:
     * After completing the above, change
     * it to use compiled vertex arrays.
     *
     * EXERCISE:
     * Verify my windings are correct here ;).
     */
    static GLfloat v0[] = { -1.0f, -1.0f,  1.0f };
    static GLfloat v1[] = {  1.0f, -1.0f,  1.0f };
    static GLfloat v2[] = {  1.0f,  1.0f,  1.0f };
    static GLfloat v3[] = { -1.0f,  1.0f,  1.0f };
    static GLfloat v4[] = { -1.0f, -1.0f, -1.0f };
    static GLfloat v5[] = {  1.0f, -1.0f, -1.0f };
    static GLfloat v6[] = {  1.0f,  1.0f, -1.0f };
    static GLfloat v7[] = { -1.0f,  1.0f, -1.0f };
    static GLubyte red[]    = { 255,   0,   0, 255 };
    static GLubyte green[]  = {   0, 255,   0, 255 };
    static GLubyte blue[]   = {   0,   0, 255, 255 };
    static GLubyte white[]  = { 255, 255, 255, 255 };
    static GLubyte yellow[] = {   0, 255, 255, 255 };
    static GLubyte black[]  = {   0,   0,   0, 255 };
    static GLubyte orange[] = { 255, 255,   0, 255 };
    static GLubyte purple[] = { 255,   0, 255,   0 };

    /* Clear the color and depth buffers. */
    glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

    /* We don't want to modify the projection matrix. */
    glMatrixMode( GL_MODELVIEW );
    glLoadIdentity( );
    gluLookAt(playerX, playerY, playerZ, playerX+targetX, playerY+targetY, playerZ+targetZ, 0, 1, 0);
    // ^ this:  // first 3 are your position, second 3 are where you're looking (target), last 3 are Up (where your head is pointing, aka how much you've tilted your head. keep at 0 1 0)


    /* Rotate. */
    glRotatef( angle, 0.0, 1.0, 0.0 ); // rotates EVERY vertex (point) in the world around the position specified by the three last values. this is Very Bad and must be Replaced Immediately Please

    if( should_rotate ) {

        if( ++angle > 360.0f ) {
            angle = 0.0f;
        }

    }
    
    

    /* Send our triangle data to the pipeline. */
    glBegin( GL_TRIANGLES );

    glColor4ubv( red );
    glVertex3fv( v0 );
    glColor4ubv( green );
    glVertex3fv( v1 );
    glColor4ubv( blue );
    glVertex3fv( v2 );

    glColor4ubv( red );
    glVertex3fv( v0 );
    glColor4ubv( blue );
    glVertex3fv( v2 );
    glColor4ubv( white );
    glVertex3fv( v3 );

    glColor4ubv( green );
    glVertex3fv( v1 );
    glColor4ubv( black );
    glVertex3fv( v5 );
    glColor4ubv( orange );
    glVertex3fv( v6 );

    glColor4ubv( green );
    glVertex3fv( v1 );
    glColor4ubv( orange );
    glVertex3fv( v6 );
    glColor4ubv( blue );
    glVertex3fv( v2 );

    glColor4ubv( black );
    glVertex3fv( v5 );
    glColor4ubv( yellow );
    glVertex3fv( v4 );
    glColor4ubv( purple );
    glVertex3fv( v7 );

    glColor4ubv( black );
    glVertex3fv( v5 );
    glColor4ubv( purple );
    glVertex3fv( v7 );
    glColor4ubv( orange );
    glVertex3fv( v6 );

    glColor4ubv( yellow );
    glVertex3fv( v4 );
    glColor4ubv( red );
    glVertex3fv( v0 );
    glColor4ubv( white );
    glVertex3fv( v3 );

    glColor4ubv( yellow );
    glVertex3fv( v4 );
    glColor4ubv( white );
    glVertex3fv( v3 );
    glColor4ubv( purple );
    glVertex3fv( v7 );

    glColor4ubv( white );
    glVertex3fv( v3 );
    glColor4ubv( blue );
    glVertex3fv( v2 );
    glColor4ubv( orange );
    glVertex3fv( v6 );

    glColor4ubv( white );
    glVertex3fv( v3 );
    glColor4ubv( orange );
    glVertex3fv( v6 );
    glColor4ubv( purple );
    glVertex3fv( v7 );

    glColor4ubv( green );
    glVertex3fv( v1 );
    glColor4ubv( red );
    glVertex3fv( v0 );
    glColor4ubv( yellow );
    glVertex3fv( v4 );

    glColor4ubv( green );
    glVertex3fv( v1 );
    glColor4ubv( yellow );
    glVertex3fv( v4 );
    glColor4ubv( black );
    glVertex3fv( v5 );

    glEnd( );
    
    

    /*
     * EXERCISE:
     * Draw text telling the user that 'Spc'
     * pauses the rotation and 'Esc' quits.
     * Do it using vetors and textured quads.
     */

    /*
     * Swap the buffers. This this tells the driver to
     * render the next frame from the contents of the
     * back-buffer, and to set all rendering operations
     * to occur on what was the front-buffer.
     *
     * Double buffering prevents nasty visual tearing
     * from the application drawing on areas of the
     * screen that are being updated at the same time.
     */
    SDL_GL_SwapBuffers( );
}







static void setup_opengl( int width, int height )
{
    float ratio = (float) width / (float) height;

    /* Our shading model--Gouraud (smooth). */
    glShadeModel( GL_SMOOTH );

    /* Culling. */
    glCullFace( GL_BACK );
    glFrontFace( GL_CCW );
    glEnable( GL_CULL_FACE );

    /* Set the clear color. */
    glClearColor( 0, 0, 0, 0 );

    /* Setup our viewport. */
    glViewport( 0, 0, width, height );

    /*
     * Change to the projection matrix and set
     * our viewing volume.
     */
    glMatrixMode( GL_PROJECTION );
    glLoadIdentity( );
    /*
     * EXERCISE:
     * Replace this with a call to glFrustum.
     */
    gluPerspective( 60.0, ratio, 1.0, 1024.0 );
}









void game_window() {

}





int main(int argv, char** args) {

AllocConsole(); // tells mingw to stop being a lil shit and lets me use the console
freopen("CONOUT$", "w", stdout); // removes the standard "send output to output file and errors to error file" logic
freopen("CONOUT$", "w", stderr); // we're killing the author with this one fazgang

for (int i = 0, j = 0; i < 9; j++) {
if(j > 20) { j = 0; i++; }
PLAYER_LIST[i].username[j] = '\0';
}

PLAYER_LIST[0].username[0] = 'c';
PLAYER_LIST[0].username[1] = 'c';
PLAYER_LIST[0].username[2] = 'z';
PLAYER_LIST[0].username[3] = '\0';
 // just for testing that the username handling works
   // it doesn't :)
firstEverHitbox.MinX = -1.0f;
firstEverHitbox.MinY = -1.0f;
firstEverHitbox.MinZ = -1.0f;
firstEverHitbox.MaxX = 1.0f;
firstEverHitbox.MaxY = 1.0f;
firstEverHitbox.MaxZ = 1.0f;

    int hasSentUsername = 0;
    printf("Name can be up to 20 characters. NAME: ");
	char username[20];
	scanf("%s", &username);
    char packet_data_str[80] = "2|";

	

	printf("%s", packet_data_str);


    


    if(enet_initialize() != 0) {
        printf("\nYeah so the ENet intialize thing got fucked up, sorry. Yeah it broke everything. Idk how to fix it, yeahh, sorry. Yeah, you're gonna spend all day trying to find the answer. Yeah. Sorry.\nif(enet_initialize() != 0) was successful. That's bad :(\n");
        return EXIT_FAILURE;
    }
    atexit(enet_deinitialize);

    ENetHost* client;
    client = enet_host_create(NULL, 1, 1, 0, 0); // first thing is nothing dw bout it // second & third are how many people you can have basically. go to 4:20 at https://www.youtube.com/watch?v=FxrKS_1zE9s to see why cuz i forgor // last 2 r bandwith limits i think. smth bandwith related.

    if(client == NULL) {
        printf("\nFailed tryna make a-the client.\n");
        return EXIT_FAILURE;
    }

    ENetAddress address;
    ENetEvent event;      // data received from server
    ENetPeer* peer;       // basically the server?? awesome lmao i love code // or like the middleman to connect to us to it // methinks
    // yeah so the peer thing is where we'll be sending data somewhat. that's why we only got the one (1) in the second thing in enet_host_create bc this is where we'll send it
    enet_address_set_host(&address, "127.0.0.1"); // this needs to be done automatically. hard-coded for now.
    address.port = 7777; // really just use any, but idk which are taken so we'll take that other dude's number bc i, too, like the number 7 (golden number)

    peer = enet_host_connect(client, &address, 1, 0); // establishes a (THE) connection w server (my goat)
    if(peer == NULL) {
        printf("\nPeer ain't init'd, dawg. You done fucked up.\n");
        return EXIT_FAILURE;
    }

    if(enet_host_service(client, &event, 5000) > 0 && event.type == ENET_EVENT_TYPE_CONNECT) { // checks if we got stuff thru
        printf("\nConnection to [DESTINATION] WORKED! :D\n");
    }
    else {
        enet_peer_reset(peer);
        puts("\nConnection to [DESTINATION] didn't work.\n");
        return EXIT_SUCCESS; // I mean yeah we didn't connect but this time it's not that bad so
    }

	




    

    // GAME LOOP
    const int SCREEN_WIDTH = 1080;
    const int SCREEN_HEIGHT = 720;

    SDL_Event SDLevent;

    if( SDL_Init( SDL_INIT_VIDEO ) < 0 )
    {
        printf( "SDL could not initialize! SDL_Error: %s\n", SDL_GetError() );
    }
    



	GLdouble sine_input_x = 0;
	GLdouble sine_input_z = 90;
    




    float ratio = (float) SCREEN_WIDTH / (float) SCREEN_HEIGHT;

    /* Our shading model--Gouraud (smooth). */
    glShadeModel( GL_SMOOTH );

    /* Culling. */
    glCullFace( GL_BACK );
    glFrontFace( GL_CCW );
    glEnable( GL_CULL_FACE );

    /* Set the clear color. */
    glClearColor( 0, 0, 0, 0 );

    /* Setup our viewport. */
    glViewport( 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT );

    /*
     * Change to the projection matrix and set
     * our viewing volume.
     */
    glMatrixMode( GL_PROJECTION );
    glLoadIdentity( );
    /*
     * EXERCISE:
     * Replace this with a call to glFrustum.
     */
    gluPerspective( 60.0, ratio, 1.0, 1024.0 );


    
    info = SDL_GetVideoInfo( );
    bpp = info->vfmt->BitsPerPixel;


    SDL_GL_SetAttribute( SDL_GL_RED_SIZE, 5 );
    SDL_GL_SetAttribute( SDL_GL_GREEN_SIZE, 5 );
    SDL_GL_SetAttribute( SDL_GL_BLUE_SIZE, 5 );
    SDL_GL_SetAttribute( SDL_GL_DEPTH_SIZE, 16 );
    SDL_GL_SetAttribute( SDL_GL_DOUBLEBUFFER, 1 );


    flags = SDL_OPENGL; // setting it to   SDL_OPENGL | SDL_FULLSCREEN   will make it fullscreen. maybe figure out what that's about


    SDL_SetVideoMode( SCREEN_WIDTH, SCREEN_HEIGHT, bpp, flags );

    setup_opengl( SCREEN_WIDTH, SCREEN_HEIGHT );
    
    
    int is_key_down_w;
    int is_key_down_a;
    int is_key_down_s;
    int is_key_down_d;
    int is_key_down_space;
    int is_key_down_lshift;
	int is_key_down_left;
	int is_key_down_right;
    int is_key_down_b;
    
    
    
    
    
    
    int width, height, nrChannels; // rename width and height to something obviously unmistakably texture-specific
    unsigned char *data = stbi_load("BigBricks.bmp", &width, &height, &nrChannels, 0);
    
    unsigned int texture;
    glGenTextures(1, &texture);
    
    glBindTexture(GL_TEXTURE_2D, texture);
    // set the texture wrapping/filtering options (on the currently bound texture object)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        
    }
    else
    {
        printf("Texture BigBricks fucking died :pensive:");
    }
    stbi_image_free(data);
        

    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // const char* packetPos = 0010; // THIS PIECE A' FUCK CODE IS NOW IN [FOREVER CODE JAIL] FOR ITS CRIMES OF MAKING THIS EVEN MORE FUCKING DIFFICULT GODDAMN //
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    
    
    
    //send_packet("1|367862578", sizeof("1|367862578"), peer); //test line
	// we have a proper packet format now, this doesn't have an ID so it bricks the server

    int quit = false;

    while(quit == false) {
        

	ID_VERIFY_TIMER += 1;

	if(ID_VERIFY_TIMER >= 60) { char tempychar[] = "1|"; memcpy(packet_data_str, tempychar, sizeof(packet_data_str)); strcat(packet_data_str, OWN_ID); send_packet(packet_data_str, sizeof(packet_data_str), peer); ID_VERIFY_TIMER = 0; }

	if(sine_input_x > 360) {
		sine_input_x -= 360;
	}
	if(sine_input_x < -0) {
		sine_input_x += 360;
	}
	if(sine_input_z > 360) {
		sine_input_z -= 360;
	}
	if(sine_input_z < 0) {
		sine_input_z += 360;
	}

	targetX = sin( (0.01745329252*sine_input_x) )*0.1; // convert to radians before inputting
	targetZ = sin( (0.01745329252*sine_input_z) )*0.1; // (the sin() function only takes radians as input)


        /* Draw the screen. */
        draw_screen( );
        
        
        //send_packet(packetPos, sizeof(char), peer); // moved just outta the game loop for now ^
        


        while( SDL_PollEvent( &SDLevent ) ){
            // the difference between case and if is that case operates inside a switch, and basically compares its value to the switch value (the same as an if) // it's a different format that looks cleaner for some // tho I'm pretty sure a switch inside a switch doesn't work lmfao so I'm sticking to ifs and elses // im so dipshit coded. i may be stupid fr? ',:/
        switch(SDLevent.type){
            case SDL_KEYDOWN:
                printf("Key %i pressed\n", SDLevent.key.keysym.sym);
                switch(SDLevent.key.keysym.sym){
                case SDLK_ESCAPE:
                        quit = true;
                        break;
                case SDLK_a:
                        is_key_down_a = 1;
                        break;
                case SDLK_d:
                        is_key_down_d = 1;
                        break;
                case SDLK_w:
                        is_key_down_w = 1;
                        break;
                case SDLK_s:
                        is_key_down_s = 1;
                        break;
                case SDLK_SPACE:
                        is_key_down_space = 1;
                        break;
                case SDLK_LSHIFT:
                        is_key_down_lshift = 1;
                        break;
                
                case SDLK_LEFT:
                        is_key_down_left = 1;
			break;
                				// something about the order of these two fucks is making only one of em work for some reason? only the second one wants to fuckin do something, but the print works just fine, so idk???
                                // nvm i removed the breaks by accidet :p // works beautifully now
                case SDLK_RIGHT:
                        is_key_down_right = 1;
                        break;
                case SDLK_b:
                        is_key_down_b = 1;
			break;
                        
                default:

                break;
                }
                break;

                case SDL_KEYUP:
                switch(SDLevent.key.keysym.sym) {
                    printf("Key release detected\n", SDLevent.key.keysym.sym);
                    
                    case SDLK_a:
                        is_key_down_a = 0;
                        break;
                    case SDLK_d:
                        is_key_down_d = 0;
                        break;
                    
                    case SDLK_w:
                        is_key_down_w = 0;
                        break;
                    case SDLK_s:
                        is_key_down_s = 0;
                        break;
                    case SDLK_SPACE:
                        is_key_down_space = 0;
                        break;
                    case SDLK_LSHIFT:
                        is_key_down_lshift = 0;
                        break;
		case SDLK_LEFT:
			is_key_down_left = 0;
			break;
		case SDLK_RIGHT:
			is_key_down_right = 0;
			break;
                    case SDLK_b:
                        is_key_down_b = 0;
                        shoot(playerX, playerY, playerZ, targetX, targetY, targetZ);
                        break;
                    default:
                    break;
                }
                break;
                

                if (SDLevent.type == SDL_QUIT) {
                    quit = true;
                }
                
            
            default:
            break;
            }
            
        } //end of  while( SDL_PollEvent( &SDLevent ) )
            
        
        
        if (is_key_down_a == 1) { playerX += targetZ; playerZ -= targetX; }
        if (is_key_down_d == 1) { playerX -= targetZ; playerZ += targetX; }
        if (is_key_down_lshift == 1) { playerY -= 0.1; }
        if (is_key_down_space == 1) { playerY += 0.1; }
        if (is_key_down_w == 1) { playerZ += targetZ; playerX += targetX; }
        if (is_key_down_s == 1) { playerZ -= targetZ; playerX -= targetX; }
	if (is_key_down_left == 1) { sine_input_x += 1; sine_input_z += 1; }
	if (is_key_down_right == 1) { sine_input_x -= 1; sine_input_z -= 1; }



        while(enet_host_service(client, &event, 20) > 0) {

            switch(event.type) {
                
                case ENET_EVENT_TYPE_RECEIVE:
                    printf ("A packet of length %u containing %s was received from %c on channel %u.\n",
                        event.packet -> dataLength,
                        event.packet -> data,
                        event.peer -> address.host,
                        event.peer -> address.port,
                        event.channelID);
			ParseData(event.packet->data);
                    break;

                

                // copied this case from below in case server crashes
                case ENET_EVENT_TYPE_DISCONNECT:
                    printf("\nSERVER CRASHED\n	SERVER CRASHED\n		SERVER CRASHED\n			SERVER CRASHED\nnot guaranteed but that's probably what happened :p");
                    quit = true;
                    break;
                // idk how good it is that we have two of these, but. now you know.
            }


	if(hasSentUsername == 0) {
		strcat(packet_data_str, OWN_ID);
		strcat(packet_data_str, "|");
		strcat(packet_data_str, username);
		send_packet(packet_data_str, sizeof(packet_data_str), peer);
		hasSentUsername = 1;
}
    
        }
    
    }

    //Disconnect client
    enet_peer_disconnect(peer, 0);

    //Quit SDL subsystems
    SDL_Quit();

    // END OF DA GAME LOOP


    while(enet_host_service(client, &event, 3000) > 0) {
        switch(event.type) {
            case ENET_EVENT_TYPE_RECEIVE:
                enet_packet_destroy(event.packet);
                break;
            case ENET_EVENT_TYPE_DISCONNECT:
                puts("Disconnect successfully!");
                break;
        }
    } // end of while ^
    return EXIT_SUCCESS;

}