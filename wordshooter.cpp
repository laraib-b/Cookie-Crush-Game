//============================================================================
// Name        : cookie-crush.cpp
// Author      : Sibt ul Hussain
// Version     :
// Copyright   : (c) Reserved
// Description : Basic 2D game of Cookie  Crush...
//============================================================================
#ifndef WORD_SHOOTER_CPP
#define WORD_SHOOTER_CPP

//#include <GL/gl.h>
//#include <GL/glut.h>
#include <iostream>
#include<string>
#include<cmath>
#include<fstream>
#include<AL/al.h>
#include<AL/alc.h>
#include<AL/alut.h>
#include "util.h"
using namespace std;
// defining single line functions....
#define MAX(A,B) ((A) > (B) ? (A):(B)) // returns maximum of A and B
#define MIN(A,B) ((A) < (B) ? (A):(B)) // returns minimum of A and B
#define ABS(A) ((A) < (0) ? -(A):(A))
#define FPS 60 //frames per second got a fixed value

string * dictionary; //dictionary is a pointer to string object, means dictionary can store address of a string object
int dictionarysize = 370099;
#define KEY_ESC 27 // A // Macro definition, fixed value of KEY_ESC everywhere

// 20,30,30
const int bradius = 30; // ball radius in pixels...

int width = 930, height = 660;
int byoffset = bradius;
ALuint source;
ALuint Audio4al;
int nxcells = (width - bradius) / (2 * bradius);
int nycells = (height - byoffset /*- bradius*/) / (2 * bradius);
int nfrows = 2; // initially number of full rows //
float score = 0;
int **board; // 2D-arrays for holding the data...
int bwidth = 130;
int bheight = 10;
int bsx, bsy;
const int nalphabets = 26;
enum alphabets {
	AL_A, AL_B, AL_C, AL_D, AL_E, AL_F, AL_G, AL_H, AL_I, AL_J, AL_K, AL_L, AL_M, AL_N, AL_O, AL_P, AL_Q, AL_R, AL_S, AL_T, AL_U, AL_W, AL_X, AL_y, AL_Z
};
GLuint texture[nalphabets];
GLuint tid[nalphabets];
string tnames[] = { "a.bmp", "b.bmp", "c.bmp", "d.bmp", "e.bmp", "f.bmp", "g.bmp", "h.bmp", "i.bmp", "j.bmp",
"k.bmp", "l.bmp", "m.bmp", "n.bmp", "o.bmp", "p.bmp", "q.bmp", "r.bmp", "s.bmp", "t.bmp", "u.bmp", "v.bmp", "w.bmp",
"x.bmp", "y.bmp", "z.bmp" };
GLuint mtid[nalphabets];
int awidth = 60, aheight = 60; // 60x60 pixels cookies...


//USED THIS CODE FOR WRITING THE IMAGES TO .bin FILE
void RegisterTextures_Write()
//Function is used to load the textures from the
// files and display
{
	// allocate a texture name
	glGenTextures(nalphabets, tid);
	vector<unsigned char> data;
	ofstream ofile("image-data.bin", ios::binary | ios::out);
	// now load each cookies data...

	for (int i = 0; i < nalphabets; ++i) {

		// Read current cookie

		ReadImage(tnames[i], data);
		if (i == 0) {
			int length = data.size();
			ofile.write((char*)&length, sizeof(int));
		}
		ofile.write((char*)&data[0], sizeof(char) * data.size());

		mtid[i] = tid[i];
		// select our current texture
		glBindTexture(GL_TEXTURE_2D, tid[i]);

		// select modulate to mix texture with color for shading
		glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

		// when texture area is small, bilinear filter the closest MIP map
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
			GL_LINEAR_MIPMAP_NEAREST);
		// when texture area is large, bilinear filter the first MIP map
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		// if wrap is true, the texture wraps over at the edges (repeat)
		//       ... false, the texture ends at the edges (clamp)
		bool wrap = true;
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S,
			wrap ? GL_REPEAT : GL_CLAMP);
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T,
			wrap ? GL_REPEAT : GL_CLAMP);

		// build our texture MIP maps
		gluBuild2DMipmaps(GL_TEXTURE_2D, 3, awidth, aheight, GL_RGB,
			GL_UNSIGNED_BYTE, &data[0]);
	}
	ofile.close();

}
void RegisterTextures()
/*Function is used to load the textures from the
* files and display*/
{
	// allocate a texture name
	glGenTextures(nalphabets, tid);

	vector<unsigned char> data;
	ifstream ifile("image-data.bin", ios::binary | ios::in);

	if (!ifile) {
		cout << " Couldn't Read the Image Data file ";
		//exit(-1);
	}
	// now load each cookies data...
	int length;
	ifile.read((char*)&length, sizeof(int));
	data.resize(length, 0);
	for (int i = 0; i < nalphabets; ++i) {
		// Read current cookie
		//ReadImage(tnames[i], data);
		/*if (i == 0) {
		int length = data.size();
		ofile.write((char*) &length, sizeof(int));
		}*/
		ifile.read((char*)&data[0], sizeof(char)* length);

		mtid[i] = tid[i];
		// select our current texture
		glBindTexture(GL_TEXTURE_2D, tid[i]);

		// select modulate to mix texture with color for shading
		glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

		// when texture area is small, bilinear filter the closest MIP map
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
			GL_LINEAR_MIPMAP_NEAREST);
		// when texture area is large, bilinear filter the first MIP map
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		// if wrap is true, the texture wraps over at the edges (repeat)
		//       ... false, the texture ends at the edges (clamp)
		bool wrap = true;
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S,
			wrap ? GL_REPEAT : GL_CLAMP);
		glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T,
			wrap ? GL_REPEAT : GL_CLAMP);

		// build our texture MIP maps
		gluBuild2DMipmaps(GL_TEXTURE_2D, 3, awidth, aheight, GL_RGB,
			GL_UNSIGNED_BYTE, &data[0]);
	}
	ifile.close();
}
void DrawAlphabet(const alphabets &cname, int sx, int sy, int cwidth = 60, //we simply call it whenever we want, we donot have to define it ourselves
	int cheight = 60)
	/*Draws a specfic cookie at given position coordinate
	* sx = position of x-axis from left-bottom
	* sy = position of y-axis from left-bottom
	* cwidth= width of displayed cookie in pixels
	* cheight= height of displayed cookiei pixels.
	* */
{
	float fwidth = (float)cwidth / width * 2, fheight = (float)cheight
		/ height * 2;
	float fx = (float)sx / width * 2 - 1, fy = (float)sy / height * 2 - 1;

	glPushMatrix();
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, mtid[cname]);
	glBegin(GL_QUADS);
	glTexCoord2d(0.0, 0.0);
	glVertex2d(fx, fy);
	glTexCoord2d(1.0, 0.0);
	glVertex2d(fx + fwidth, fy);
	glTexCoord2d(1.0, 1.0);
	glVertex2d(fx + fwidth, fy + fheight);
	glTexCoord2d(0.0, 1.0);
	glVertex2d(fx, fy + fheight);
	glEnd();

	glColor4f(1, 1, 1, 1);

	//	glBindTexture(GL_TEXTURE_2D, 0);

	glDisable(GL_TEXTURE_2D);
	glPopMatrix();

	//glutSwapBuffers();
}
int GetAlphabet() {
	return GetRandInRange(1, 26); //returns some number (as in int)
	//However A is 0...hmm...
}

//i am indexing my canvas from yop left as a matrix, that is height of top most row is height-120
//and that is 540 px so index is 0 using cx formula and last row where height is below 60 is row 9th

//max width 930/60 gives 15 columns indexing zero to 14 from left

void Pixels2Cell(int px, int py, int & cx, int &cy) {
	// cx is cell/row index
	//cy is cell/column index 
	//px is the xpx2 
	//py is the ypx2
	//to convert them into indexes we need to divide by 60
	//dividing ypx2 by 60 will give row index
	//dividing xpx2 by 60 will give column index
	//these indexes will be used by arr to display the shooter and stick at required position
	
	cy = px / 60;
	
	// cx = 10 - (py / 60);
	cx = 9 - (py / 60); //10 will not work bcz indexing starts from 0 
}
void Cell2Pixels(int cx, int cy, int & px, int &py)
// converts the cell coordinates to pixel coordinates...
{
	px = cy * 60;                // Convert column index to x-pixel
    py = (10 - cx) * 60;         // Convert row index to y-pixel
}
void DrawShooter(int sx, int sy, int cwidth = 60, int cheight = 60)

{
	float fwidth = (float)cwidth / width * 2, fheight = (float)cheight
		/ height * 2;
	float fx = (float)sx / width * 2 - 1, fy = (float)sy / height * 2 - 1;

	glPushMatrix();
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, -1);
	glBegin(GL_QUADS);
	glTexCoord2d(0.0, 0.0);
	glVertex2d(fx, fy);
	glTexCoord2d(1.0, 0.0);
	glVertex2d(fx + fwidth, fy);
	glTexCoord2d(1.0, 1.0);
	glVertex2d(fx + fwidth, fy + fheight);
	glTexCoord2d(0.0, 1.0);
	glVertex2d(fx, fy + fheight);
	glEnd();

	glColor4f(1, 1, 1, 1);

	//	glBindTexture(GL_TEXTURE_2D, 0);

	glDisable(GL_TEXTURE_2D);
	glPopMatrix();

	//glutSwapBuffers();
}
/*
* Main Canvas drawing function.
* */

//Variables

bool click = false;
bool shooter = true;
bool stick = false;
bool gamerunning = true;
bool randomflag = true;
bool spacebar = false;

int xpx = 10; //initial location of first cookie (given in skeleton code)Owner avatar PF-Cookie-Crush
int ypx;
int dx = 0;
int dy = 0;
int ClickPositionX = width / 2;
int ClickPositionY = 0;
int rowindex = 0; //canvas row index
int colindex = 0; //canvas column index
int xpx2 = width / 2;
int ypx2 = 10;
int delx = 0;
int dely = 0;
int rowindex1 = 0;
int colindex1 = 0;
int tempx = 0;
int tempy = 0;
int xpx3 = 250;
int burst = 0;
int timeleft = 7200;


bool AlreadyDisplayed[10][15];
string AlphabetsArray[2][15]; //we need a string array because we can't deal with 0-25 values when we will be 
//comparing with dictionary values, as dictionary itself is a string array so forst we better "convert"
//those alphabet numbers/indexes/values to the actual alphabets >>> simply a is 0 so 0 + 65 is 'A' and 0 + 97 is 'a'
//dictionary holds small alphabets so with each value of arr[][] if we add 97 we get the corresponding alphabet
//character stores in Actual alphabet array damn
string words3[2][13];
string words4[2][12];
string words5[2][13];
bool alreadyusedindex[2][15] = {false};

int OriginalHeightOfRows = height - 120;

void InitializingArrays(){

	Pixels2Cell(width, OriginalHeightOfRows, rowindex, colindex);

	// for(int i=2; i <= rowindex+9 ; i++){
	// 	for(int j=0; j <= 14 ; j++){
	// 		board[i][j] = -1; //giving out of range number to get an empty canvas
	// 	}
	// }

	//remember rows are actually 10 but last index is 9 so rowindex max value can be 9
	//columns are 15 so last index is 14

	
	board = new int*[10]; //basic concept of DMA ---> made an array of pointers of 10 rows

	for(int i=0; i<10; i++){ 
		board[i] = new int[15]; //each element/pointer points to an array of 15 elements (basically columns)
	}

	for(int i=2; i <= 9 ; i++){
		for(int j=0; j <= 14 ; j++){
			board[i][j] = -1; //giving out of range number to get an empty canvas
		}
	}

	for(int i=0; i<2; i++){
		for(int j=0; j<15 ; j++){
			AlreadyDisplayed[i][j] = true;
		}
	}

	for(int i=2; i <= rowindex+9; i++){
		for(int j=0; j <= 14; j++){
			AlreadyDisplayed[i][j] = false;
		}
	}

}

void GetRandomAlphabets(){
	//this function is used to simply populate an array with alphabets
	for(int i=0; i<2; i++){
		for(int j=0; j<15; j++){
			
			board[i][j] = GetAlphabet();

		}
	}
}

int cookie1 = GetAlphabet();
int cookie2 = GetAlphabet();

void Shooter(){

	cookie1 = cookie2;
	cookie2 = GetAlphabet();
}

void Music(){

	alutInit(0, NULL); //v imp, cuz connects the application to the OpenAL library
	//must be called first otherwise next functions won't work

	Audio4al =alutCreateBufferFromFile("music.wav"); //storing data from file into
	//a format that can be processed by ALUT now, otherwise it can't function 

	alGenSources(1,&source); //simply generates some sort of "sound source"

	alSourcei(source, AL_BUFFER,Audio4al); //now scource is connected to the audio
	//created earlier to store audio data from music file

	alSourcei(source,AL_LOOPING,AL_TRUE); //for looping audio until explicitly stopped

	alSourcePlay(source); //will play the sound from source, actual function that plays sound <3

}

string newword[10][15];
void ReappearCookies(int i, int j){

	board[i][j] = GetAlphabet();
	newword[i][j] = board[i][j] + 97;
	cout << endl << "new letter: " << newword[i][j] << endl;
}

void BurstCookies(){

	for(int i=0; i<2; i++)
	{
		for(int j=0; j<15;j++)
		{
			AlphabetsArray[i][j] = board[i][j] + 97;
		}
	}

	ofstream file("Words.txt"); //open file in write mode

	
	for(int i=0; i<2; i++){

		for(int j=0; j<15; j++){

			for(int k=0; k<=dictionarysize; k++){

				if(j<=10 && !alreadyusedindex[i][j] && !alreadyusedindex[i][j+1] && !alreadyusedindex[i][j+2] && !alreadyusedindex[i][j+3] && !alreadyusedindex[i][j+4]){

					words5[i][j] = AlphabetsArray[i][j] + AlphabetsArray[i][j+1] + AlphabetsArray[i][j+2] + AlphabetsArray[i][j+3] + AlphabetsArray[i][j+4];
					words4[i][j] = AlphabetsArray[i][j] + AlphabetsArray[i][j+1] + AlphabetsArray[i][j+2] + AlphabetsArray[i][j+3];
					words3[i][j] = AlphabetsArray[i][j] + AlphabetsArray[i][j+1] + AlphabetsArray[i][j+1];
				
					if(words5[i][j] == dictionary[k]){

						file << words5[i][j] <<endl;
						// words5[i][j] = ""; //marker

						AlphabetsArray[i][j] = "";
						AlphabetsArray[i][j+1] = "";
						AlphabetsArray[i][j+2] = "";
						AlphabetsArray[i][j+3] = "";
						AlphabetsArray[i][j+4] = "";

						alreadyusedindex[i][j] = true;          
						alreadyusedindex[i][j+1] = true;
						alreadyusedindex[i][j+2] = true;
						alreadyusedindex[i][j+3] = true;
						alreadyusedindex[i][j+4] = true;

						// board[i][j] = -1;
						// board[i][j+1] = -1;
						// board[i][j+2] = -1;
						// board[i][j+3] = -1;
						// board[i][j+4] = -1;

						ReappearCookies(i,j);
						ReappearCookies(i,j+1);
						ReappearCookies(i,j+2);
						ReappearCookies(i,j+3);
						ReappearCookies(i,j+4);


						score += 5;
						burst += 1;

						cout << "burst word: " << words5[i][j] << " " << i << " " << j << endl;
						// break;

					}
					else if(words4[i][j] == dictionary[k]){

						file << words4[i][j] <<endl;
						// words5[i][j] = ""; //marker

						AlphabetsArray[i][j] = "";
						AlphabetsArray[i][j+1] = "";
						AlphabetsArray[i][j+2] = "";
						AlphabetsArray[i][j+3] = "";


						alreadyusedindex[i][j] = true;          
						alreadyusedindex[i][j+1] = true;
						alreadyusedindex[i][j+2] = true;
						alreadyusedindex[i][j+3] = true;

						// board[i][j] = -1;
						// board[i][j+1] = -1;
						// board[i][j+2] = -1;
						// board[i][j+3] = -1;

						ReappearCookies(i,j);
						ReappearCookies(i,j+1);
						ReappearCookies(i,j+2);
						ReappearCookies(i,j+3);

						score += 4;
						burst += 1;

						cout  << "burst word: " << words4[i][j] << " " << i << " " << j << endl;
						// break;

					}
					else if(words3[i][j] == dictionary[k]){

						file << words3[i][j] <<endl;
						// words3[i][j] = ""; //marker

						AlphabetsArray[i][j] = "";
						AlphabetsArray[i][j+1] = "";
						AlphabetsArray[i][j+2] = "";

						alreadyusedindex[i][j] = true;          
						alreadyusedindex[i][j+1] = true;
						alreadyusedindex[i][j+2] = true;

						// board[i][j] = -1;
						// board[i][j+1] = -1;
						// board[i][j+2] = -1;

						ReappearCookies(i,j);
						ReappearCookies(i,j+1);
						ReappearCookies(i,j+2);
					

						score += 3;
						burst += 1;

						cout << "burst word: " << words3[i][j] << " " << i << " " << j << endl;
						// break;

					}
				
				
				}

				else if(j<=11 && !alreadyusedindex[i][j] && !alreadyusedindex[i][j+1] && !alreadyusedindex[i][j+2] && !alreadyusedindex[i][j+3]){
				
					words4[i][j] = AlphabetsArray[i][j] + AlphabetsArray[i][j+1] + AlphabetsArray[i][j+2] + AlphabetsArray[i][j+3];
					words3[i][j] = AlphabetsArray[i][j] + AlphabetsArray[i][j+1] + AlphabetsArray[i][j+1];

					if(words4[i][j] == dictionary[k]){

						file << words4[i][j] <<endl;
						// words5[i][j] = ""; //marker

						AlphabetsArray[i][j] = "";
						AlphabetsArray[i][j+1] = "";
						AlphabetsArray[i][j+2] = "";
						AlphabetsArray[i][j+3] = "";


						alreadyusedindex[i][j] = true;          
						alreadyusedindex[i][j+1] = true;
						alreadyusedindex[i][j+2] = true;
						alreadyusedindex[i][j+3] = true;

						// board[i][j] = -1;
						// board[i][j+1] = -1;
						// board[i][j+2] = -1;
						// board[i][j+3] = -1;

						ReappearCookies(i,j);
						ReappearCookies(i,j+1);
						ReappearCookies(i,j+2);
						ReappearCookies(i,j+3);

						score += 4;
						burst += 1;

						cout << "burst word: " << words4[i][j] << " " << i << " " << j << endl;
						// break;

					}
					else if(words3[i][j] == dictionary[k]){

						file << words3[i][j] <<endl;
						// words3[i][j] = ""; //marker

						AlphabetsArray[i][j] = "";
						AlphabetsArray[i][j+1] = "";
						AlphabetsArray[i][j+2] = "";

						alreadyusedindex[i][j] = true;          
						alreadyusedindex[i][j+1] = true;
						alreadyusedindex[i][j+2] = true;

						// board[i][j] = -1;
						// board[i][j+1] = -1;
						// board[i][j+2] = -1;

						ReappearCookies(i,j);
						ReappearCookies(i,j+1);
						ReappearCookies(i,j+2);

						score += 3;
						burst += 1;

						cout << "burst word: " << words3[i][j] << " " << i << " " << j << endl;
						// break;

					}
				
				}
				
				else if(j<=12 && !alreadyusedindex[i][j] && !alreadyusedindex[i][j+1] && !alreadyusedindex[i][j+2]){

				
					words3[i][j] = AlphabetsArray[i][j] + AlphabetsArray[i][j+1] + AlphabetsArray[i][j+1];

					if(words3[i][j] == dictionary[k]){

						file << words3[i][j] <<endl;
						// words3[i][j] = ""; //marker

						AlphabetsArray[i][j] = "";
						AlphabetsArray[i][j+1] = "";
						AlphabetsArray[i][j+2] = "";

						alreadyusedindex[i][j] = true;          
						alreadyusedindex[i][j+1] = true;
						alreadyusedindex[i][j+2] = true;

						// board[i][j] = -1;
						// board[i][j+1] = -1;
						// board[i][j+2] = -1;

						ReappearCookies(i,j);
						ReappearCookies(i,j+1);
						ReappearCookies(i,j+2);

						score += 3;
						burst += 1;

						cout << "burst word: " << words3[i][j] << " " << i << " " << j << endl;
						// break;

					}
				
				}

				if(burst>=4){
					break;
				}			
				
			}
		}
	}


	
	file.close();

}

void DisplayFunction() {
	// set the background color using function glClearColor.
	// to change the background play with the red, green and blue values below.
	// Note that r, g and b values must be in the range [0,1] where 0 means dim red and 1 means pure red and so on.
	//#if 0
	glClearColor(1.0/*Red Component*/, 1.0/*Green Component*/,
		1.0/*Blue Component*/, 0.0 /*Alpha component*/); // Red==Green==Blue==1 --> White Colour
	glClear(GL_COLOR_BUFFER_BIT); //Update the colors

	//write your drawing commands here or call your drawing functions...
	if(timeleft>=0){
		if(timeleft==0){
			gamerunning = false;
		}
		timeleft--;
	}
	if(gamerunning){
		ypx = height - 120;
		for(int i=0; i<10; i++){
			for(int j=0; j<15; j++){
				// cout << "board[" << i << "][" << j << "] = " << board[i][j] << "xpx = " << xpx << "ypx = " << ypx << endl;
				if(board[i][j] != -1){
					DrawAlphabet((alphabets)board[i][j], xpx, ypx , awidth, aheight); 
					
				}
				xpx += 60;
				
			}

			xpx = 10; //must reset for next row
			ypx -= 60; //decrement by 60 for second row
		}

		if(randomflag){ //a boolean flag whose state changes once it runs is only executed once when display function is called

			BurstCookies();

			randomflag = false;
		}

		DrawAlphabet((alphabets)cookie1, xpx2 , ypx2 , awidth, aheight); //drawing my main shooter
		DrawAlphabet((alphabets)cookie2, width-100 , 10 , awidth, aheight); //drawing the next shooter 

		if( (xpx2>=(width-30)) || (xpx2<=10) ){
			dx = -dx; //will set delx negative
		}

		if(click){

			xpx2 += dx/FPS;
			ypx2 += dy/FPS;


			if(ypx2 >= height - 240){

				
				click = false;
				shooter = true;
				
				Pixels2Cell(xpx2,ypx2,rowindex1,colindex1);

				cout<<endl<<"xpx2: "<<xpx2;
				cout<<endl<<"colindex1: "<<colindex1;
				cout<<endl<<"ypx2: "<<ypx2;
				cout<<endl<<"rowindex1: "<<rowindex1;

				if(!AlreadyDisplayed[rowindex1][colindex1]){ //was initially empty

					board[rowindex1][colindex1] = cookie1;

					AlreadyDisplayed[rowindex1][colindex1] = true; //now it's filled
					// AlreadyDisplayed[rowindex1+1][colindex1] = false; //cell below is empy
					// AlreadyDisplayed[rowindex1][colindex1+1] = false; //cell to right is empty
					// AlreadyDisplayed[rowindex1][colindex1-1] = false; //cell to leftis empty

					
					// Cell2Pixels(rowindex1,colindex1,tempx,tempy); no need of this for now
					stick = true;
					
				}
				else if(!AlreadyDisplayed[rowindex1+1][colindex1]){
					board[rowindex1+1][colindex1] = cookie1;
					AlreadyDisplayed[rowindex1+1][colindex1] = true;
					stick = true;
				}
				else if(!AlreadyDisplayed[rowindex1][colindex1+1]){
					board[rowindex1][colindex1+1] = cookie1;
					AlreadyDisplayed[rowindex1][colindex1+1] = true;
					stick = true;
				}
				else if(!AlreadyDisplayed[rowindex1][colindex1-1]){
					AlreadyDisplayed[rowindex1][colindex1-1] = true;
					board[rowindex1][colindex1-1] = cookie1;
					stick = true;
				}
				
				
				ypx2 = 10;
				xpx2 = width/2;
			}

			

		}

		
		if(shooter)
		{	
			Shooter();
			shooter = false;
		}
	

		DrawString(40, height - 20, width, height + 5, "Score: " + Num2Str(score), colors[VIOLET]);

	}
	else{
		

		DrawAlphabet((alphabets)6, xpx3 , height/2 , awidth, aheight);
		DrawAlphabet((alphabets)0, xpx3+60 , height/2 , awidth, aheight);
		DrawAlphabet((alphabets)12, xpx3+120 , height/2 , awidth, aheight);
		DrawAlphabet((alphabets)4, xpx3+180 , height/2 , awidth, aheight);

		DrawAlphabet((alphabets)14, xpx3+300 , height/2 , awidth, aheight);
		DrawAlphabet((alphabets)21, xpx3+360 , height/2 , awidth, aheight);
		DrawAlphabet((alphabets)4, xpx3+420 , height/2 , awidth, aheight);
		DrawAlphabet((alphabets)17, xpx3+480 , height/2 , awidth, aheight);

		DrawString(465, height/2 - 120, width, height + 5, "Score: " + Num2Str(score), colors[BLUE_VIOLET]);
	}
	
	

	



	
	DrawString(width / 2 - 30, height - 25, width, height, "Time Left:" + Num2Str(timeleft/FPS) + " secs", colors[RED]);
	DrawString(width - 200, height - 25, width, height, "Laraib 24i-2544", colors[BLACK]);

	// #----------------- Write your code till here ----------------------------#
	//DO NOT MODIFY THESE LINES
	DrawShooter((width / 2) - 35, 0, bwidth, bheight);
	glutSwapBuffers();
	//DO NOT MODIFY THESE LINES..
}

/* Function sets canvas size (drawing area) in pixels...
*  that is what dimensions (x and y) your game will have
*  Note that the bottom-left coordinate has value (0,0) and top-right coordinate has value (width-1,height-1)
* */
void SetCanvasSize(int width, int height) {
	/*glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(0, width, 0, height, -1, 1); // set the screen size to given width and height.*/
}

/*This function is called (automatically) whenever any non-printable key (such as up-arrow, down-arraw)
* is pressed from the keyboard
*
* You will have to add the necessary code here when the arrow keys are pressed or any other key is pressed...
*
* This function has three argument variable key contains the ASCII of the key pressed, while x and y tells the
* program coordinates of mouse pointer when key was pressed.
*
* */

void NonPrintableKeys(int key, int x, int y) {
	if (key == GLUT_KEY_LEFT /*GLUT_KEY_LEFT is constant and contains ASCII for left arrow key*/) {
		// what to do when left key is pressed...
		xpx2 -= 15;
	}
	else if (key == GLUT_KEY_RIGHT /*GLUT_KEY_RIGHT is constant and contains ASCII for right arrow key*/) {
		xpx2 += 15;
	}
	else if (key == GLUT_KEY_UP/*GLUT_KEY_UP is constant and contains ASCII for up arrow key*/) {
		ypx2 += 15;
	}
	else if (key == GLUT_KEY_DOWN/*GLUT_KEY_DOWN is constant and contains ASCII for down arrow key*/) {
		ypx2 -= 15;
	}

	/* This function calls the Display function to redo the drawing. Whenever you need to redraw just call
	* this function*/
	/*
	glutPostRedisplay();
	*/
}
/*This function is called (automatically) whenever your mouse moves witin inside the game window
*
* You will have to add the necessary code here for finding the direction of shooting
*
* This function has two arguments: x & y that tells the coordinate of current position of move mouse
*
* */

void MouseMoved(int x, int y) {
	//If mouse pressed then check than swap the balls and if after swaping balls dont brust then reswap the balls

}

/*This function is called (automatically) whenever your mouse button is clicked witin inside the game window
*
* You will have to add the necessary code here for shooting, etc.
*
* This function has four arguments: button (Left, Middle or Right), state (button is pressed or released),
* x & y that tells the coordinate of current position of move mouse
*
* */

void MouseClicked(int button, int state, int x, int y) {

	if (button == GLUT_LEFT_BUTTON) // dealing only with left button
	{
		if (state == GLUT_UP)
		{
			click = true;

			ClickPositionX = x; //to get more precise hitting cuz each alphabet is 60 x 60
			ClickPositionY = height - y;

			//cout<<x<<endl<<y;

			//setting the coordinated of click aligned to coordinates of canvas since the origin of both 
			//is different
			dx = x - width/2; //gives del x
			dy = height - y - 10; //gives del y according to the coordinated of canvas
			//we get the total distance between the cursor where we clicked and the original position
			//of shooter cookie
			//we calculate the distance for both x and y axes
			//to increment the position of displayed shooter every second we can divide this xdiff and ydiff
			//by any big number so that small increments occur and step by step shooter moves accordingly

			// slope = dy/dx; //useless :(

		}
	}
	else if (button == GLUT_RIGHT_BUTTON) // dealing with right button
	{

	}
	glutPostRedisplay();
}
/*This function is called (automatically) whenever any printable key (such as x,b, enter, etc.)
* is pressed from the keyboard
* This function has three argument variable key contains the ASCII of the key pressed, while x and y tells the
* program coordinates of mouse pointer when key was pressed.
* */
void PrintableKeys(unsigned char key, int x, int y) {
	if (key == KEY_ESC/* Escape key ASCII*/) {
		exit(1); // exit the program when escape key is pressed.
	}
	if (key == 32) {
		
		spacebar = true;
		ypx2 += 15;
		
	}
}

/*
* This function is called after every 1000.0/FPS milliseconds
* (FPS is defined on in the beginning).
* You can use this function to animate objects and control the
* speed of different moving objects by varying the constant FPS.
*
* */
void Timer(int m) {

	glutPostRedisplay();
	glutTimerFunc(1000.0/FPS, Timer, 0);
}

/*
* our gateway main function
* */
int main(int argc, char*argv[]) {

	InitRandomizer(); // seed the random number generator...
	//Dictionary for matching the words. It contains the 370099 words.

	//dictionary is also dynamically created and it is already being "read" or "searched" so i can use it anywhere for checking

	dictionary = new string[dictionarysize]; 
	ReadWords("words_alpha.txt", dictionary); // dictionary is an array of strings
	//print first 5 words from the dictionary
	for(int i=0; i < 10; ++i) //this printing is done on terminal while canvas displays
		cout<< " word "<< i << " =" << dictionary[i] <<endl;

	//Write your code here for filling the canvas with different Alphabets. You can use the Getalphabet function for getting the random alphabets

	InitializingArrays();
	GetRandomAlphabets();
	Music();

	glutInit(&argc, argv); // initialize the graphics library...
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA); // we will be using color display mode
	glutInitWindowPosition(50, 50); // set the initial position of our window
	glutInitWindowSize(width, height); // set the size of our window
	glutCreateWindow("Laraib 24i-1544 DS B ITCs Word Shooter"); // set the title of our game window
	//SetCanvasSize(width, height); // set the number of pixels...

	// Register your functions to the library,
	// you are telling the library names of function to call for different tasks.
	RegisterTextures();

	glutDisplayFunc(DisplayFunction); // tell library which function to call for drawing Canvas.
	glutSpecialFunc(NonPrintableKeys); // tell library which function to call for non-printable ASCII characters
	glutKeyboardFunc(PrintableKeys); // tell library which function to call for printable ASCII characters
	glutMouseFunc(MouseClicked);
	glutPassiveMotionFunc(MouseMoved); // Mouse

	//// This function tells the library to call our Timer function after 1000.0/FPS milliseconds...
	glutTimerFunc(1000.0/FPS, Timer, 0);
	//timer fucntions probably works in a way that display dunction is called every second i guess 
	//display behaves like a loop

	//// now handle the control to library and it will call our registered functions when
	//// it deems necessary...

	glutMainLoop();

	for(int i=0; i<10; i++) {
    	delete[] board[i]; // deleting  each row 
	}
	delete[] board; //deleting the whole array and de allocating memory 
	board = nullptr; //just a good practice 
	

	return 1;
}
#endif /* */
