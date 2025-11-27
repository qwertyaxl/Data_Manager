#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>
#include<windows.h>
#include<conio.h>
#define MAX 10000 // Melakukan Inisialisasi awal
#define red     "\x1B[31m"
#define green   "\x1B[32m"
#define yellow  "\x1B[33m"
#define blue    "\x1B[34m"
#define reset   "\x1B[0m"
struct Data { // Inisialisasi Struct untuk menyimpan data 
	char location1[101];
	char location2[101];
	int price, room, bathroom, carpark;
	char type[101];
	char furnish[101];
};
struct Data datafile[MAX]; // Inisialisasi Global Variabel dari Struct yang di buat
int index = 0; // Inisialisasi Global Variabel int index
char temp[MAX];
char *hapus = "                                                                        "; // Global variabel yang di gunakan untuk menghapus isi console per line
void clearInput() { // Function untuk menghilangkan Buffer dari input user selama animasi
    while (_kbhit()) {
        _getch();
    }
}
void setFullScreen() { // Function untuk membuat console menjadi fullscreen
    keybd_event(VK_MENU, 0x38, 0, 0);
    keybd_event(VK_RETURN, 0x1c, 0, 0);
    keybd_event(VK_RETURN, 0x1c, KEYEVENTF_KEYUP, 0);
    keybd_event(VK_MENU, 0x38, KEYEVENTF_KEYUP, 0);
}
void cleanBuffer() { // Function untuk menghilangkan Buffer dari input yang bukan enter
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
int ConsoleHeight() { // Function untuk menghitung tinggi dari console (di pakai dalam menentukan koordinat untuk animasi fade)
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    return csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
}
void swap(struct Data *a, struct Data *b){ // Function untuk melakukan swap
	struct Data temp = *a;
	*a = *b;
	*b = temp;
}
void fade(char *text, int durationSeconds, int x, int y); // Melakukan Inisialisasi Function agar
void gotoxy(int x, int y); 							// kodingan dari function dapat dilakukan di bawah int main
void bubblesort(struct Data datafile[], int panjang, int Sort, char kolom[]);
void main_menu();
void logo();
void menu1();
void menu2();
void menu3();
void menu4();
void menu5();

int main(){ // Tempat dimana seluruh kode di jalankan
	setFullScreen();
	FILE *data = fopen("file.csv", "r");
	if (data == NULL) {
		perror ("Error\n");
	} else {
		fgets(temp, sizeof(temp), data); 
		while (fgets(temp, sizeof(temp), data) != NULL) {	
			sscanf(temp, "%[^,],%[^,],%d,%d,%d,%d,%[^,],%[^\n]\n", &datafile[index].location1, &datafile[index].location2, &datafile[index].price,
			&datafile[index].room, &datafile[index].bathroom, &datafile[index].carpark, &datafile[index].type, &datafile[index].furnish);
			index++;
		}
	}
	fclose(data); // Line 54 - 64 digunakan untuk membaca dan menyimpan isi dari file
	printf("\033[?25l"); 
	char choice = '\0';
	logo();
	system("cls");
	while(1){
	main_menu();
	printf("\033[?25h");
	if(scanf("%c", &choice) != 1){
		cleanBuffer();
		gotoxy(13,6);
		printf("%s", hapus);
		gotoxy(13,6);
	} else{
	switch(choice){
		case '1':{
			menu1();
			break;
		}
		case '2':{
			menu2();
			break;
		}
		case '3':{
			menu3();
			break;
		}
		case '4':{
			menu4();
			break;
		}
		case '5':{
			menu5();
			return 0;	
		}
		case '\n':{
			gotoxy(13,6);
		}
	}
}
}	
	return 0;
}
void logo(){ // Function untuk menampilkan logo aplikasi di awal
	Sleep(200);
	gotoxy(10,0);
	printf("%s    ____        __           __  ___%s\n", red,reset);gotoxy(10,1);Sleep(200);
    printf("%s   / __ \\____ _/ /_____ _   /  |/  /___ _____  ____ _____ ____  _____%s\n", red, reset);gotoxy(10,2);Sleep(200);
    printf("%s  / / / / __ `/ __/ __ `/  / /|_/ / __ `/ __ \\/ __ `/ __ `/ _ \\/ ___/%s\n", green, reset);gotoxy(10,3);Sleep(200);
    printf("%s / /_/ / /_/ / /_/ /_/ /  / /  / / /_/ / / / / /_/ / /_/ /  __/ /    %s\n", green, reset);gotoxy(10,4);Sleep(200);
    printf("%s/_____/\\__,_/\\__/\\__,_/  /_/  /_/\\__,_/_/ /_/\\__,_/\\__, /\\___/_/     %s\n", blue,reset);gotoxy(10,5);Sleep(200);
    printf("%s                                                  /____/            %s\n", blue,reset);gotoxy(10,6);Sleep(200);
    char enter[] = {"Press Enter To Continue"};
    fade(enter, 5, 10, 7);
}
void fade(char *text, int durationSeconds, int x, int y) { // funtion untuk animasi tulisan
	char ch;
	y++;
	gotoxy(x,y-1);
	printf("\n");
	while(1){
		if (_kbhit()) {
            ch = _getch();
            clearInput();
    }if (ch == '\r' || ch == '\n') {
    	gotoxy(x,y);
    	printf("%s",hapus);
    	printf("\033[0m\n");
    	printf("\033[?25l");
            break;
        }
    int steps = 30;  
    int delayMicroseconds = (durationSeconds * 500000) / (2 * steps);
    int i = 0;
    for ( i = 0; i < steps; i++) {
        printf("\033[?25l"); 
        printf("\033[2K");   
        printf("\033[1;1H");    
        printf("\033[38;2;%d;%d;%dm", i * (255 / steps), i * (255 / steps), i * (255 / steps));  
		gotoxy(x,y);
        printf("         %s", text);
        fflush(stdout);
        usleep(delayMicroseconds);
    }      
    
    usleep(durationSeconds * 500000 / 2);
    if (_kbhit()) {
            ch = _getch();
            clearInput();
    }if (ch == '\r' || ch == '\n') {
    	gotoxy(x,y);
    	printf("%s",hapus);
		printf("\033[0m\n");    	
    	printf("\033[?25l");
            break;
        }	
    int j = 0;
    for (j = steps - 1; j >= 0; j--) {
        printf("\033[?25l"); 
        printf("\033[2K");   
        printf("\033[1;1H");    
        printf("\033[38;2;%d;%d;%dm", j * (255 / steps), j * (255 / steps), j * (255 / steps));  
        gotoxy(x,y);
		printf("         %s", text);
        fflush(stdout);
        usleep(delayMicroseconds);
    }
    printf("\033[0m\n"); 
    printf("\033[?25l");
    gotoxy(x,y);
    if (_kbhit()) {
            ch = _getch();
            clearInput();
    }if (ch == '\r' || ch == '\n') {
    	gotoxy(x,y);
    	printf("%s",hapus);
    	printf("\033[0m\n");
    	printf("\033[?25l");
            break;
        }
}
}
void gotoxy(int x, int y) { // Function untuk memindahkan posisi kursor
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
void main_menu(){ // Function untuk menampilkan isi menu
	Sleep(150);
	printf("What do you want to do?\n"); Sleep(250);
	printf("Display Data\n"); Sleep(250);
	printf("Search Data\n"); Sleep(250);
	printf("Sort Data\n"); Sleep(250);
	printf("Export Data\n"); Sleep(250);
	printf("Exit\n"); Sleep(250);
	printf("Your choice: ");
}
void menu1(){ // Function untuk menu 1 ( Menampilkan isi dari file berdasarkan input user)
	int rows = 0;
	printf("Number of rows: ");
	scanf("%d", &rows);
	int i = 0;
	Sleep(100);
	printf("%-20s %-20s %-15s %-10s %-10s %-10s %-15s %-20s\n", "Location", "City", "Price", "Rooms", "Bathroom", "Carpark", "Type", "Furnish");Sleep(100);
	for (i = 0; i < rows; i++) {
	Sleep(50);
	printf("%-20s %-20s %-15d %-10d %-10d %-10d %-15s %-20s\n", datafile[i].location1, datafile[i].location2, datafile[i].price, datafile[i].room, 
	datafile[i].bathroom, datafile[i].carpark, datafile[i].type, datafile[i].furnish);
	}
	printf("\n\n");
	char enter[] = {"Press Enter To Continue"};
    fade(enter, 5, 25, ConsoleHeight() - 3);
    getchar();
    system("cls");
}
void menu2(){ // Function untuk menu 2 ( Melakukan Searching berdasarkan keinginan user)
	int findInt = 0; 
	char kolom[25];
	printf("Choose column: \n");
	printf("[Location, City, Price, Rooms, Bathroom, Carpark, Type, Furnish]");
	do{
	gotoxy(15, 7);
	scanf("%s", kolom);	
	getchar();
	if(strcmp(kolom, "Location") == 0 || strcmp(kolom, "City") == 0 || strcmp(kolom, "Price") == 0 ||
	strcmp(kolom, "Rooms") == 0 || strcmp(kolom, "Bathroom") == 0 || strcmp(kolom, "Carpark") == 0 ||
	strcmp(kolom, "Type") == 0 || strcmp(kolom, "Furnish") == 0){
		gotoxy(0,8);
		printf("%s",hapus);
		gotoxy(15,9);
		printf("%s", hapus);
		break;
	} else{
		gotoxy(15,7);
		printf("%s", hapus);
		gotoxy(15,9);
		printf("%s[INVALID]%s",red,reset);	
		continue;
	}
	}while(1);
	gotoxy(0,8);
	char find[200];
	printf("What data do you want to find? ");
	scanf("%s", find);
	getchar();
	if(strcmp(kolom, "Price") == 0 || strcmp(kolom, "Rooms") == 0 || strcmp(kolom, "Bathrooms") == 0
	|| strcmp(kolom, "Carpark") == 0) findInt = atoi(find); 
	int i = 0;
	int flag = 0;
	int FLAG = 0; 
	for(i = 0; i < index; i++){
		if (strcmp(kolom, "Location") == 0 && strcmp(find, datafile[i].location1) == 0) flag = 1;
		else if (strcmp(kolom, "City") == 0 && strcmp(find, datafile[i].location2) == 0) flag = 1;
		else if (strcmp(kolom, "Price") == 0 && findInt == datafile[i].price) flag = 1;
		else if (strcmp(kolom, "Rooms") == 0 && findInt == datafile[i].room) flag = 1;
		else if (strcmp(kolom, "Bathrooms") == 0 && findInt == datafile[i].bathroom) flag = 1;
		else if (strcmp(kolom, "Carpark") == 0 && findInt == datafile[i].carpark) flag = 1;
		else if (strcmp(kolom, "Type") == 0 && strcmp(find, datafile[i].type) == 0) flag = 1;
		else if (strcmp(kolom, "Furnish") == 0 && strcmp(find, datafile[i].furnish) == 0) flag = 1;
		
		if (flag == 1) {
			printf("Data found. Detail of data:\n");
			FLAG = 1;
			break;
			}
	}
	int j = 0;
	Sleep(100);
	printf("%-20s %-20s %-15s %-10s %-10s %-10s %-15s %-20s\n", "Location", "City", "Price", "Rooms", "Bathroom", "Carpark", "Type", "Furnish");Sleep(100);
	for (j = 0; j < index; j++) {
		int count = 0;
		if (strcmp(kolom, "Location") == 0 && strcmp(find, datafile[j].location1) == 0)
		count = 1;	
		else if (strcmp(kolom, "City") == 0 && strcmp(find, datafile[j].location2) == 0)
		count = 1;	
		else if (strcmp(kolom, "Price") == 0 && findInt == datafile[j].price)
		count = 1;	
		else if (strcmp(kolom, "Rooms") == 0 && findInt == datafile[j].room)
		count = 1;	
		else if (strcmp(kolom, "Bathrooms") == 0 && findInt == datafile[j].bathroom)
		count = 1;	
		else if (strcmp(kolom, "Carpark") == 0 && findInt == datafile[j].carpark)
		count = 1;	 
		else if (strcmp(kolom, "Type") == 0 && strcmp(find, datafile[j].type) == 0)
		count = 1;	 
		else if (strcmp(kolom, "Furnish") == 0 && strcmp(find, datafile[j].furnish) == 0)
		count = 1;
		if(count)
		printf("%-20s %-20s %-15d %-10d %-10d %-10d %-15s %-20s\n", datafile[i].location1, datafile[i].location2, datafile[i].price, datafile[i].room, 
		datafile[i].bathroom, datafile[i].carpark, datafile[i].type, datafile[i].furnish);				
	}
	if(!FLAG){
		printf("Data not found!");
	}
	printf("\n\n");
	char enter[] = {"Press Enter To Continue"};
	fade(enter, 5, 25, ConsoleHeight() - 3);
	system("cls");
}
void bubbleSort(struct Data datafile[], int panjang, int Sort, char kolom[]) { // Function buat sorting
    int i, j;
    for (i = 0; i < panjang; i++) {
        for (j = 0; j < panjang - 1 - i; j++) {
            int comparisonResult = 0;
            if (strcmp(kolom, "Location") == 0) {
                comparisonResult = strcmp(datafile[j].location1, datafile[j + 1].location1);
            } else if (strcmp(kolom, "City") == 0) {
                comparisonResult = strcmp(datafile[j].location2, datafile[j + 1].location2);
            } else if (strcmp(kolom, "Price") == 0) {
                comparisonResult = datafile[j].price - datafile[j + 1].price;
            } else if (strcmp(kolom, "Rooms") == 0 || strcmp(kolom, "Room") == 0) {
                comparisonResult = datafile[j].room - datafile[j + 1].room;
            } else if (strcmp(kolom, "Bathroom") == 0) {
                comparisonResult = datafile[j].bathroom - datafile[j + 1].bathroom;
            } else if (strcmp(kolom, "Carpark") == 0) {
                comparisonResult = datafile[j].carpark - datafile[j + 1].carpark;
            } else if (strcmp(kolom, "Type") == 0) {
                comparisonResult = strcmp(datafile[j].type, datafile[j + 1].type);
            } else if (strcmp(kolom, "Furnish") == 0) {
                comparisonResult = strcmp(datafile[j].furnish, datafile[j + 1].furnish);
            }
            if (Sort && comparisonResult > 0) {
                swap(&datafile[j], &datafile[j+1]);
            } else if(!Sort && comparisonResult < 0){
            	swap(&datafile[j], &datafile[j+1]);
			}
        }
    }
}
void menu3(){ // Function untuk menu 3 ( Melakukan Sorting berdasarkan keinginan user)
	char kolom[155];
	printf("Choose column: \n");
	printf("[Location, City, Price, Rooms, Bathroom, Carpark, Type, Furnish]");	
	do{
	gotoxy(15, 7);
	scanf("%s", kolom);	
	getchar();
	if(strcmp(kolom, "Location") == 0 || strcmp(kolom, "City") == 0 || strcmp(kolom, "Price") == 0 ||
	strcmp(kolom, "Rooms") == 0 || strcmp(kolom, "Bathroom") == 0 || strcmp(kolom, "Carpark") == 0 ||
	strcmp(kolom, "Type") == 0 || strcmp(kolom, "Furnish") == 0){
		gotoxy(0,8);
		printf("%s",hapus);
		gotoxy(15,9);
		printf("%s", hapus);
		break;
	} else{
		gotoxy(15,7);
		printf("%s", hapus);
		gotoxy(15,9);
		printf("%s[INVALID]%s",red,reset);	
		continue;
	}	
	}while(1);
	gotoxy(0,8);
	printf("Sort ascending or descending? \n");
	gotoxy(5,9);
	printf("[asc / dsc]");
	char sort[100];
	int Sort = 0;
	do{
		gotoxy(30, 8);
		scanf("%s", sort);
		getchar();
		if(strcmp(sort, "asc") == 0){
			Sort = 1;
			gotoxy(0,9);
			printf("%s",hapus);
			gotoxy(15,10);
			printf("%s", hapus);
			break;
		} else if(strcmp(sort, "dsc") == 0){
			Sort = 0;
			gotoxy(0,9);
			printf("%s",hapus);
			gotoxy(15,10);
			printf("%s", hapus);
			break;
		} else{
			gotoxy(30,8);
			printf("%s", hapus);
			gotoxy(15,10);
			printf("%s[INVALID]%s",red,reset);	
			continue;
		}
	}while(1);
	gotoxy(0,9);
	printf("%-20s %-20s %-15s %-10s %-10s %-10s %-15s %-20s\n", "Location", "City", "Price", "Rooms", "Bathroom", "Carpark", "Type", "Furnish");
	bubbleSort(datafile, index-1, Sort, kolom);
	int i = 0;
	for (i = 0; i < 10; i++) {
	Sleep(20);
	printf("%-20s %-20s %-15d %-10d %-10d %-10d %-15s %-20s\n", datafile[i].location1, datafile[i].location2, datafile[i].price, datafile[i].room, 
	datafile[i].bathroom, datafile[i].carpark, datafile[i].type, datafile[i].furnish);
	}
	char enter[] = {"Press Enter To Continue"};
    fade(enter, 5, 25, ConsoleHeight() - 3);
    system("cls");
}
void menu4(){ // Function untuk menu 4 ( Melakukan Export FILE berdasarkan keinginan user)
	char filename[1000];
	getchar();
	printf("File name: ");
	scanf("%[^\n]", filename);
	getchar();
	printf("Data successfully written into file %s.csv\n", filename);
	FILE *exportFile = fopen(strcat(filename, ".csv"), "w");
		if (exportFile == NULL) {
			printf("Error\n");
		} else {
			//export judul 
			fprintf(exportFile, "%-15s,%-15s,%-15s,%-15s,%-15s,%-15s,%-15s,%-15s\n", "Location", "City", "Price", "Rooms", "Bathroom", "Carpark", "Type", "Furnish");
			int i = 0;
			for ( i = 0; i < index; i++) { //export isi file
			    fprintf(exportFile, "%-15s,%-15s,%d,%d,%d,%d,%-15s,%-15s\n", datafile[i].location1, datafile[i].location2, datafile[i].price, datafile[i].room,
			    datafile[i].bathroom, datafile[i].carpark, datafile[i].type, datafile[i].furnish);
			}
			fclose(exportFile);
	}

	char enter[] = {"Press Enter To Continue"};
    fade(enter, 5 , 25, ConsoleHeight() - 3);
    system("cls");
}
void menu5(){// Function buat menu 5 dan animasi exit nya
	system("cls");
	int i = 0, j = 0;
    int height = ConsoleHeight();
    for(i = 0; i < height - 13; i++){
    	system("cls");
    	for(j = 0; j < 1; j++){
    		gotoxy(0,i+j);
    		printf("%s .----------------.  .----------------.  .----------------.  .-----------------. .----------------.  .----------------. \n", red);gotoxy(0,i+j+1);
    		printf("%s| .--------------. || .--------------. || .--------------. || .--------------. || .--------------. || .--------------. |\n",red);gotoxy(0,i+j+2);
    		printf("%s| |  _________   | || |  ____  ____  | || |      __      | || | ____  _____  | || |  ___  ____   | || |    _______   | |\n",green);gotoxy(0,i+j+3);
    		printf("%s| | |  _   _  |  | || | |_   ||   _| | || |     /  \\     | || ||_   \\|_   _| | || | |_  ||_  _|  | || |   /  ___  |  | |\n",green);gotoxy(0,i+j+4);
    		printf("%s| | |_/ | | \\_|  | || |   | |__| |   | || |    / /\\ \\    | || |  |   \\ | |   | || |   | |_/ /    | || |  |  (__ \\_|  | |\n",green);gotoxy(0,i+j+5);
    		printf("%s| |     | |      | || |   |  __  |   | || |   / ____ \\   | || |  | |\\ \\| |   | || |   |  __'.    | || |   '.___`-.   | |\n",blue);gotoxy(0,i+j+6);
    		printf("%s| |    _| |_     | || |  _| |  | |_  | || | _/ /    \\ \\_ | || | _| |_\\   |_  | || |  _| |  \\ \\_  | || |  |`\\____) |  | |\n",blue);gotoxy(0,i+j+7);
    		printf("%s| |   |_____|    | || | |____||____| | || ||____|  |____|| || ||_____|\\____| | || | |____||____| | || |  |_______.'  | | \n",blue);gotoxy(0,i+j+8);
    		printf("%s| |              | || |              | || |              | || |              | || |              | || |              | |\n",yellow);gotoxy(0,i+j+9);
    		printf("%s| '--------------' || '--------------' || '--------------' || '--------------' || '--------------' || '--------------' |\n",yellow);gotoxy(0,i+j+10);
    		printf("%s '----------------'  '----------------'  '----------------'  '----------------'  '----------------'  '----------------' %s\n",yellow, reset);gotoxy(0,i+j+11);
		}
		Sleep(100);
	}
	for(i = height - 13; i > 0; i--){
    	system("cls");
    	for(j = 0; j < 1; j++){
    		gotoxy(0,i+j);
    		printf("%s .----------------.  .----------------.  .----------------.  .-----------------. .----------------.  .----------------. \n", red);gotoxy(0,i+j+1);
    		printf("%s| .--------------. || .--------------. || .--------------. || .--------------. || .--------------. || .--------------. |\n",red);gotoxy(0,i+j+2);
    		printf("%s| |  _________   | || |  ____  ____  | || |      __      | || | ____  _____  | || |  ___  ____   | || |    _______   | |\n",green);gotoxy(0,i+j+3);
    		printf("%s| | |  _   _  |  | || | |_   ||   _| | || |     /  \\     | || ||_   \\|_   _| | || | |_  ||_  _|  | || |   /  ___  |  | |\n",green);gotoxy(0,i+j+4);
    		printf("%s| | |_/ | | \\_|  | || |   | |__| |   | || |    / /\\ \\    | || |  |   \\ | |   | || |   | |_/ /    | || |  |  (__ \\_|  | |\n",green);gotoxy(0,i+j+5);
    		printf("%s| |     | |      | || |   |  __  |   | || |   / ____ \\   | || |  | |\\ \\| |   | || |   |  __'.    | || |   '.___`-.   | |\n",blue);gotoxy(0,i+j+6);
    		printf("%s| |    _| |_     | || |  _| |  | |_  | || | _/ /    \\ \\_ | || | _| |_\\   |_  | || |  _| |  \\ \\_  | || |  |`\\____) |  | |\n",blue);gotoxy(0,i+j+7);
    		printf("%s| |   |_____|    | || | |____||____| | || ||____|  |____|| || ||_____|\\____| | || | |____||____| | || |  |_______.'  | |\n",blue);gotoxy(0,i+j+8);
    		printf("%s| |              | || |              | || |              | || |              | || |              | || |              | |\n",yellow);gotoxy(0,i+j+9);
    		printf("%s| '--------------' || '--------------' || '--------------' || '--------------' || '--------------' || '--------------' |\n",yellow);gotoxy(0,i+j+10);
    		printf("%s '----------------'  '----------------'  '----------------'  '----------------'  '----------------'  '----------------' %s\n",yellow, reset);gotoxy(0,i+j+11);
		}
		Sleep(100);
	}
	getchar();
	char enter[] = {"Press Enter To Continue"};
    fade(enter, 5 , 25, ConsoleHeight() - 3);
    gotoxy(0,i+j+14);
	return;
}	   
