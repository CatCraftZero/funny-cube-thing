// SERVER CODE
#include <stdio.h>
#include <enet/enet.h>

#define true 1
#define false 0

char currentRandomID[1];

int update_player_info_timer;
char update_player_info_packet[80];

static char CLIENT_ID; // This will keep track of our client's id.

typedef struct playerData {
	char id[1];
	char username[20];
	ENetPeer* peer;
	double x;
	double y;
	double z;
	double targetX;
	double targetY;
	double targetZ;
} playerData;

/*typedef struct playerData_clientside {
	char username[20];
	double x;
	double y;
	double z;
	double targetX;
	double targetY;
	double targetZ;
} playerData_clientside;
*/

playerData PLAYER_LIST[10];

//playerData_clientside PLAYER_LIST_CLIENTSIDE[10];



typedef struct Vector3 {
    float x;                // Vector x component
    float y;                // Vector y component
    float z;                // Vector z component
} Vector3;

void send_packet(void *data, size_t s, ENetPeer *to)
{
	ENetPacket *packet = enet_packet_create(data, s, ENET_PACKET_FLAG_RELIABLE);

	//the second parameter is the channel id
	enet_peer_send(to, 0, packet);

}

int nerd = 0;


// returns the array id of the null terminator
int findStrNullTerminator(const char* input) {
	for(int i = 0; input[i] != '\0'; i++){
		if(input[i] == '\0') { return i; }
	}
 }





void ParseData(char* data) // RIPPED RIGHT OFF https://github.com/usergames-net/basic-enet-tutorial-series/blob/main/basic-enet-tutorial-series-part2-chatapp.md
{
	// Will store the data type (e.g. 1, 2, etc)
	int data_type;

	// Will store the id of the client that is sending the data
	char id[1];

	// The meat of the packet
	int message;

	// Get first two numbers from the data (data_type and message) and put them in their respective variables
	sscanf(data,"%d|%c|%s", &data_type, &id, &message);
	

	// Switch between the different data_types
	switch(data_type)
	{
	if(data[1] != 01111100) { break; }
	if(data[3] != 01111100) { break; } // currently the server just bricks if the message isn't in the right format, might be an issue

		case 1: // data is an id
			printf("the ID %i", id[0]);
			CLIENT_ID = id[0]; // Set our id to the received id.
			//printf("%i", CLIENT_ID);
			break;

		case 2: // data is a username
			printf("the username %s, ID %i", &message, id[0]);
			for (int i = 0; i < 9; i++)
			{
				if (PLAYER_LIST[i].id[0] == id[0]) {
					memcpy(PLAYER_LIST[i].username, &message, sizeof(PLAYER_LIST[i].username));
				}
			}
			break;
		/*case 3: // data is an input
			for (int i = 0; i < 9; i++)
			{
				if (PLAYER_LIST[i].id[0] == id[0])
				{
					if(message == 1) { // input ID 1; "forward"
						PLAYER_LIST[i].
					}
				}
			}*/
		break;
		default:
		break;
	}
}






int main(int argv, char** args) { // if you remove these specific arguments in the main function it breaks bc SDL2 // DO NOT REMOVE THEM. // wonder if it still bricks w SDL1.2 // not gonna try it tho


	for(int i = 0; i < 1000; i++) {
		printf("\n%c", i);
	}

	printf("Server IP: ");
	char SERVER_IP[10];
	scanf("%s", &SERVER_IP);
	printf("Starting server...");

	currentRandomID[0] = 40;

    if(enet_initialize() != 0) {
        printf("\nYeah so the ENet intialize thing got fucked up, sorry. Yeah it broke everything. Idk how to fix it, yeahh sorry. Yeah, you're gonna spend all day trying to find the answer. Yeah. Sorry.\nif(enet_initialize() != 0) was succesful. That's bad :(\n");
        return EXIT_FAILURE;
    }
    atexit(enet_deinitialize);

    ENetAddress address;
    ENetEvent event;
    ENetHost* server;

    enet_address_set_host(&address, SERVER_IP);
    address.port = 7777;

    ENetPeer *client = 0;

    server = enet_host_create(&address, 32, 1, 0, 0); // second number is max amount of peers that can connect // I think

    if(server == NULL) {
        printf("\nFailed tryna make a-the server. (server = NULL)\n");
        return EXIT_FAILURE;
    }
    
    
    Vector3 playerPos;


	char tempChar[80];
	char emptChar[80];
	/*for(int i = 0; i < 80; i++) {
		emptChar[i] = 00000000;
	}*/
	emptChar[0] = '\0';
	printf("tempchar works, hopefully; %c", tempChar);
	memcpy(tempChar, emptChar, sizeof(tempChar));
	printf("tempChar[0]: %i", tempChar[0]);

	PLAYER_LIST[0].x = 1.0;


    // GAME LOOP AGAINW WOOOOOOOO

    while(true) {


	update_player_info_timer += 1;
	if(update_player_info_timer >= 10)
		{
			for (int i = 0, j = 0; i < 9; j++) // gets all the player data we need to send to every player and puts it inside one very convenient array that we can send
				{
					if(j > 9) { i += 1; j = 0; }
					
					
					if(PLAYER_LIST[i].id[0] != 0) {
						//printf("f");
						if(PLAYER_LIST[j].id[0] != 0) {
							memcpy(tempChar, emptChar, sizeof(tempChar));
							memcpy(update_player_info_packet, emptChar, sizeof(emptChar));
						
//printf("%c", tempChar[0]);
							strcat(update_player_info_packet, "2|"); // yeah this was char* before but i made it char[80] now, should have nuff space now. gl makin that work w the code tho, idk how the fuck imma write this
							strcat(update_player_info_packet, PLAYER_LIST[i].username); // NO LONGER CRASHES HERE, THE COMMENT TO THE RIGHT IS WRFONG :D// crashes here. something to do with array size not matching up? somehow?? cuz o memset prolly ^
							short size_of_uname = strlen(PLAYER_LIST[i].username) + 1;
							short blank_size = 20 - size_of_uname;
							char blank[blank_size + 1];
							memset(blank, 'g', blank_size);
							blank[blank_size] = '\0';

							//char double_char[sizeof(double) + 1];
							//double result;                           // code meant for the client. storing it here
							//memcpy(&result, double_char, sizeof(double));

							strcat(update_player_info_packet, blank); // fills out the rest of the username so it's always the same length
							strcat(update_player_info_packet, "|"); // it took me so long to get ts to work istg
							printf("len = %i\n", strlen(update_player_info_packet));

							memcpy(tempChar, &PLAYER_LIST[j].x, sizeof(PLAYER_LIST[j].x));
							strcat(update_player_info_packet, tempChar);       ////// okay so it DOES copy the stuff over; since everything is apparently just one big
							strcat(update_player_info_packet, ",");                // char array under the hood, it copies over nicely and we get the stuff. i just have half a clue as to how to get it *back*

							memcpy(tempChar, &PLAYER_LIST[j].y, sizeof(PLAYER_LIST[j].y));
							strcat(update_player_info_packet, tempChar);
							strcat(update_player_info_packet, ",");

							memcpy(tempChar, &PLAYER_LIST[j].z, sizeof(PLAYER_LIST[j].z));
							strcat(update_player_info_packet, tempChar);
						
							send_packet(update_player_info_packet, sizeof(update_player_info_packet), PLAYER_LIST[i].peer);
						} // end of j
					} // end of i
					else { j = 10; }
				}
			
		}
        
        // send_packet("1|01,05",sizeof("1|01,05"),client);

        while(enet_host_service(server, &event, 1000) > 0) {
            switch(event.type) {
                case ENET_EVENT_TYPE_CONNECT:
                    printf("\nClient connected from %x:%u.\n",
                        event.peer -> address.host,
                        event.peer -> address.port);

			for (int i = 0; i < 9; i++) // this immediately kills our connection to the server
            		{			      // thus we will not receive any packets and the server will not know we are there or when we disconnect
				char str_packet[80] = "1|";
                		if(PLAYER_LIST[i].peer == 0)
                		{
					printf("BAR");

					// set the peer
					PLAYER_LIST[i].peer = event.peer;
					// debug info
					printf("\nChanged player %i to %d\n", i, PLAYER_LIST[i].peer);
					printf("%d\n", event.peer);

					// set the id
					PLAYER_LIST[i].id[0] = currentRandomID[0];
					// add id to packet
					strcat(str_packet, PLAYER_LIST[i].id);
					// debug info
					printf("PLAYERLISTID=%i", PLAYER_LIST[i].id[0]);

					// insert the ID char into the packet (strcat doesn't work with chars)
					//str_packet[findStrNullTerminator(str_packet)+1] = '\0';
					//str_packet[findStrNullTerminator(str_packet)] = PLAYER_LIST[i].id[0];

					// send the packet off to the connected client
					send_packet(str_packet, sizeof(str_packet), event.peer);
					currentRandomID[0] += 1;
					PLAYER_LIST[i].x = 0.0;
					PLAYER_LIST[i].y = 0.0;
					PLAYER_LIST[i].z = 5.0;
					PLAYER_LIST[i].targetX = 0.1;
					PLAYER_LIST[i].targetY = 0.0;
					PLAYER_LIST[i].targetZ = 0.1;
					//PLAYER_LIST[i+1].address = 0;
                    			break;
                		}
				//if(i > 9) { enet_peer_reset(event.peer); }
            		}

                    client = event.peer;
                    break;
                case ENET_EVENT_TYPE_RECEIVE:
                    printf ("A packet of length %i was received from %c on channel %u, containing ",
                        event.packet -> dataLength,
                        event.peer -> address.host,
                        event.channelID);
                        
                        ParseData(event.packet->data); // Parse the receiving data.
                        
                        //memcpy(&playerPos, event.packet->data, sizeof(Vector3));

			for (int i = 0; i < 9; i++)
			{
					printf("\nID: %i, Peer: %d, Username: %s", PLAYER_LIST[i].id[0], PLAYER_LIST[i].peer, PLAYER_LIST[i].username);
			}
			// printf("\n%a\n", PLAYER_LIST);

                    if (strcmp((char*)event.packet->data, "inc")){
                        nerd++;
                        printf("nerd = %d\n", nerd);
                    }
                    break;
                case ENET_EVENT_TYPE_DISCONNECT:
			printf("Client disconnected");
                    printf("\nClient %x:%u disconnected!\n",
                        event.peer -> address.host,
                        event.peer -> address.port);
			for (int i = 0; i < 9; i++)
			{
				if (PLAYER_LIST[i].peer == event.peer) {
					PLAYER_LIST[i].id[0] = 0;
					memset(PLAYER_LIST[i].username, 0, sizeof(PLAYER_LIST[i].username));
					PLAYER_LIST[i].peer = 0;
				}
				printf("\nID: %i, Peer: %a", PLAYER_LIST[i].id[0], PLAYER_LIST[i].peer);
			}
                    //event.peer -> data = NULL // optional. mentioned by guy in video as something in other thing, just after 28:20 (at https://www.youtube.com/watch?v=FxrKS_1zE9s) // look into this if something breaks
                    break;
            } // end of switch(event.type)

        } // end of while(enet_host_service(server, &event, 1000) > 0)

    } // end of while(true)
    
    // END-A-THE GAME LOOP

    enet_host_destroy(server);

    return EXIT_SUCCESS;

}