#include <stdio.h>
#include <stdlib.h>
#include <enet/enet.h>
#include "SDL.h"
#include "SDL_opengl.h"  // don't fucking ask me why but SDL/ *NEEDS* to be specified even tho I didn't find that folder anywhere
#include "SDL_video.h"   // just don't touch the code. if you touch the defuser I'm breaking your fingers. do not touch the defuser
#include <GL/gl.h>
#include <GL/glu.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define true 1
#define false 0

static int CLIENT_ID = -1; // This will keep track of our client's id.

// temporary bc idk what vector3 is called here   \/
typedef struct Vector3 {
    float x;                // Vector x component
    float y;                // Vector y component
    float z;                // Vector z component
} Vector3;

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






/*void ParseData(char* data) // RIPPED RIGHT OFF https://github.com/usergames-net/basic-enet-tutorial-series/blob/main/basic-enet-tutorial-series-part2-chatapp.md
{
	// Will store the data type (e.g. 1, 2, etc)
	int data_type;

	// Will store the id of the client that is sending the data
	int id;

	// Get first two numbers from the data (data_type and id) and but them in their respective variables
	sscanf(data,"%d|%d", &data_type, &id);

	// Switch between the different data_types
	switch(data_type)
	{
		case 1: // data is a username
			if(id != CLIENT_ID)
			{
				// Create a new ClientData with username and add it to map at id.
				char username[20];
				sscanf(data, "%*d|%*d|%[^|]", &username);

				client_map[id] = new ClientData(id);
				client_map[id]->SetUsername(username);
			}
			break;
		case 2: // data is our ID.
			CLIENT_ID = id; // Set our id to the received id.
			break;
	}
}*/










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
    
    printf("Name can be up to 20 characters.\nNAME: ");
	char username[20];
	scanf("%s", &username);
    /*char packet_data_str[80] = "1|";
	strcat(str_data, username);
    */
    if(enet_initialize() != 0) {
        printf("\nYeah so the ENet intialize thing got fucked up, sorry. Yeah it broke everything. Idk how to fix it, yeahh, sorry. Yeah, you're gonna spend all day trying to find the answer. Yeah. Sorry.\nif(enet_initialize() != 0) was succesful. That's bad :(\n");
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
        puts("\nConnection to 127.0.0.1:7777 WORKED! :D\n");
    }
    else {
        enet_peer_reset(peer);
        puts("\nConnection to 127.0.0.1:7777 didn't work.\n");
        return EXIT_SUCCESS; // I mean yeah we didn't connect but this time it's not that bad so
    }

    send_packet(username, sizeof(username), peer);






    

    // GAME LOOP
    const int SCREEN_WIDTH = 1080;
    const int SCREEN_HEIGHT = 720;

    SDL_Event SDLevent;

    if( SDL_Init( SDL_INIT_VIDEO ) < 0 )
    {
        printf( "SDL could not initialize! SDL_Error: %s\n", SDL_GetError() );
    }
    
    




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
    
    
    
    send_packet("0|ello", sizeof("0|ello"), peer);

    int quit = false;

    while(quit == false) {
        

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
                        if (targetX == 0.1 && targetZ == 0) {
                            targetZ = -0.1;
                            break;
                        }
                        if (targetX == 0.1 && targetZ == -0.1) {
                            targetX = 0;
                            break;
                        }
                        if (targetX == 0 && targetZ == -0.1) {
                            targetX = -0.1;
                            break;
                        }
                        if (targetX == -0.1 && targetZ == -0.1) {
                            targetZ = 0;
                            break;
                        }
                        if (targetX == -0.1 && targetZ == 0) {
                            targetZ = 0.1;
                            break;
                        }
                        if (targetX == -0.1 && targetZ == 0.1) {
                            targetX = 0;
                            break;
                        }
                        if (targetX == 0 && targetZ == 0.1) {
                            targetX = 0.1;
                            break;
                        }
                        if (targetX == 0.1 && targetZ == 0.1) {
                            targetZ = 0;
                            break;
                        }
                    // this last break should never happen, as target will never not be in any of those positions ^
                    break;
                    
                
                
                case SDLK_RIGHT:
                        if (targetX == 0.1 && targetZ == 0) {
                            targetZ = 0.1;
                            break;
                        }
                        if (targetX == 0.1 && targetZ == -0.1) {
                            targetZ = 0;
                            break;
                        }
                        if (targetX == 0 && targetZ == -0.1) {
                            targetX = 0.1;
                            break;
                        }
                        if (targetX == -0.1 && targetZ == -0.1) {
                            targetX = 0;
                            break;
                        }
                        if (targetX == -0.1 && targetZ == 0) {
                            targetZ = -0.1;
                            break;
                        }
                        if (targetX == -0.1 && targetZ == 0.1) {
                            targetZ = 0;
                            break;
                        }
                        if (targetX == 0 && targetZ == 0.1) {
                            targetX = -0.1;
                            break;
                        }
                        if (targetX == 0.1 && targetZ == 0.1) {
                            targetX = 0;
                            break;
                        }
                    // this last break should never happen, as target will never not be in any of those positions ^
                    break;
                        
                        
                default:
                break;
                }
                break;

                case SDL_KEYUP:
                switch(SDLevent.key.keysym.sym) {
                    printf("Key release detected\n");
                    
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



        while(enet_host_service(client, &event, 20) > 0) {

            switch(event.type) {
                
                case ENET_EVENT_TYPE_RECEIVE:
                    printf ("A packet of length %u containing %s was received from %c on channel %u.\n",
                        event.packet -> dataLength,
                        event.packet -> data,
                        event.peer -> address.host,
                        event.peer -> address.port,
                        event.channelID);
                    break;

                

                // copied this case from below in case server crashes
                case ENET_EVENT_TYPE_DISCONNECT:
                    puts("Disconnect successfully!");
                    quit = true;
                    break;
                // idk how good it is that we have two of these, but. now you know.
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