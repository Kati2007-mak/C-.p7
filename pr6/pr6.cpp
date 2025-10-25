// pr6.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <conio.h>
#include <windows.h>
using namespace std;

struct SBody
{
	int x;
	int y;
};

struct Apple
{
	int u; 
	int q; 
};

struct Node
{
	SBody data;
	Node* prev;
	Node(SBody value) : data(value), prev (nullptr) {}
};

class Snake
{
public:
	Node* head = nullptr;
	bool w = false,
		s = false,
		a = false,
		d = true;
	bool o = true; 
	Apple apple;

	void move() {
		int x1 = head->data.x;
		int y1 = head->data.y;
		if (w) head->data.y--;
		if (s) head->data.y++;
		if (a) head->data.x--;
		if (d) head->data.x++;
		Node* temp = head->prev;
		while (temp != nullptr) {
			int x2 = temp->data.x;
			int y2 = temp->data.y;
			temp->data.x = x1;
			temp->data.y = y1;
			x1 = x2;
			y1 = y2;
			temp = temp->prev;
		}
		if (head->data.x == apple.u && head->data.y == apple.q)
		{
			com();
			o = true;
		}
	}

	void com()
	{
		if (head == nullptr) return;
		Node* temp = head;
		while (temp->prev != nullptr) {
			temp = temp->prev;
		}
		SBody ne = temp->data;
		temp->prev = new Node(ne);
	}

	bool display(int zo[20][20])
	{
		for (int i = 0; i < 20; i++) {
			for (int j = 0; j < 20; j++) {
				zo[i][j] = 0;
			}
		}
		zo[apple.q][apple.u] = 2;
		bool no = true;
		Node* temp = head;
		while (temp != nullptr) {
			if (temp->data.x >= 0 && temp->data.x < 20 && temp->data.y >= 0 && temp->data.y < 20) {
				zo[temp->data.y][temp->data.x] = 1;
			}
			temp = temp->prev;
		}
		if (head->data.x < 0 || head->data.x >= 20 || head->data.y < 0 || head->data.y >= 20) {
			no = false;
		}
		if (!o) { 
			Node* check = head->prev;
			while (check != nullptr) {
				if (head->data.x == check->data.x && head->data.y == check->data.y) {
					no = false;
				}
				check = check->prev;
			}
		}
		if (o) {
			apple = sp();
			o = false;
		}
		for (int i = 0; i < 20; i++) 
		{
			for (int j = 0; j < 20; j++) 
			{
				if (zo[i][j] == 0) 
				{
					cout << ". ";  
				}
				else if (zo[i][j] == 1) 
				{
					cout << "з ";
				}
				else if (zo[i][j] == 2) 
				{
					cout << "я ";
				}
			}
			cout << endl;
		}
		if (!no) {
			cout << "Проигрыш!" << endl;
			return false;
		}
		else {
			return true;
		}
	}

	Apple sp() {
		srand(time(NULL));
		int x = rand() % 20;
		int y = rand() % 20;
		Apple ne;
		ne.u = x;
		ne.q = y;
		return ne;
	}
};

int main()
{
	setlocale(LC_ALL, "RU");
	int zo[20][20] = { 0 };
	Snake snake;
	SBody body;
	body.x = 10;  
	body.y = 10;
	snake.head = new Node(body);
	snake.apple = snake.sp();
	bool game = true;
	cout << "Как двигается змейка :\n";
	cout << "Змейка двигается вверх (w)\n";
	cout << "Змейка двигается вниз (s)\n";
	cout << "Змейка двигается влево (a)\n";
	cout << "Змейка двигается вправо (d)\n";
	cout << "Для начала игры нажмите клавишу!!!";
	_getch();
	while (game) {
		snake.move();
		game = snake.display(zo); 
		Sleep(150);
		if (!game) return 0;
		if (_kbhit()) {
			switch (tolower(_getch())) {
			case 'w':
					snake.w = true;
					snake.s = false;
					snake.a = false;
					snake.d = false;
				break;
			case 's':
					snake.w = false;
					snake.s = true;
					snake.a = false;
					snake.d = false;
				break;
			case 'a':
					snake.w = false;
					snake.s = false;
					snake.a = true;
					snake.d = false;
				break;
			case 'd':
					snake.w = false;
					snake.s = false;
					snake.a = false;
					snake.d = true;
				break;
			}
		}
		system("cls");
	}
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
