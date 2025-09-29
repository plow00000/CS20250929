#include <iostream>
#include <Windows.h>
#include <conio.h>

using namespace std;

//enum ERenderScreenBuffer {
//    FrontBuffer = 0,
//    BackBuffer = 1
//};
//HANDLE FrontBufferHandle;
//HANDLE BackBufferHandle;
HANDLE ScreenBuffers[2];
int CurrentBufferIndex = 0;

/*int main()
{
    int CurrentHP = 30;
    int MaxHP = 100;
    float Percent = 0.0f;

    //아래와 같은 방식으로 하면 두 변수가 int형이기 때문에 연산할 때 몫만 남기고 소수점 이하는 버려진다.
    //나누기 연산자가 int형으로 감지하기 때문.
    //Percent = CurrentHP / MaxHP * 100;

	Percent = (float)CurrentHP / (float)MaxHP;

    cout << Percent << endl;

    if (Percent < 0.03f)
    {
        cout << "Same" << endl;
    }

    return 0;
}*/

/*int main()
{
    int Player[2] = { 1, 2 };
    int* P = Player;

    cout << Player[1] << endl;
    cout << *(Player + 1) << endl;
    cout << *(P + 1) << endl;

    //P와 Player를 각각 출력 시 동일한 값이 나온다. 배열의 이름은 메모리의 주소를 가지는 값이기 때문.
	//포인터 변수에 이미 만들어진 배열을 대입하면 새로운 주소에 할당해주는 건가? 아니면 그냥 주소값을 복사해주는 건가?
    //설명이 애매했다. 아마 그냥 주소값을 복사해주는 것 같다. 이런 식으로 하면 안 된다는 늬앙스가 있었다.

    return 0;
}*/

struct FCharacter
{
    //sizeof로 struct의 크기를 확인해보면 내부에 있는 멤버 변수들의 크기의 합보다 더 크게 나온다. 이유는 추후 설명
    //C언어로는 typedef를 사용해서 표현해야 더 사용이 쉽지만, C++에서는 굳이 그렇게까지 안 해도 된다.
    int X;
    int Y;
    string Shape;
};

//FCharacter Player;
//FCharacter Monster;
FCharacter Characters[2];

bool bIsRunning = true;

int KeyCode = 0;

void Input()
{
	KeyCode = _getch();
}

void MovePlayer()
{
    switch (KeyCode)
    {
    case 'w':
        Characters[0].Y = max(Characters[0].Y - 1, 0);
        break;
    case 's':
        Characters[0].Y = ++Characters[0].Y;
        break;
    case 'a':
        Characters[0].X = max(Characters[0].X - 1, 0);
        break;
    case 'd':
        Characters[0].X = ++Characters[0].X;
        break;
    case 'q':
        bIsRunning = false;
		break;
    default:
        break;
    }
}

void MoveMonster()
{
    switch (rand() % 4)
    {
    case 0: //UP
		Characters[1].Y = max(Characters[1].Y - 1, 0);
        break;
    case 1: //Right
		++Characters[1].X;
        break;
    case 2: //Down
        ++Characters[1].Y;
        break;
    case 3: //Left
        Characters[1].X = max(Characters[1].X - 1, 0);
        break;
    default:    //error
        break;
    }
}

void Tick()
{
    MovePlayer();
    MoveMonster();
}

void Clear()
{
    COORD coordScreen = { 0, 0 };   //어디서부터 지울지에 대한 지정
    DWORD cCharsWritten;    //실제로 지워진 문자 수를 반환하기 위한 포인터용 변수
	CONSOLE_SCREEN_BUFFER_INFO csbi;    //스크린 버퍼 정보 구조체 라고 자동완성을 해주더라
    DWORD dwConSize;    //스크린 버퍼의 크기. 조금 있다가 계산 들어감

    //스크린 버퍼 정보 가져오기
    GetConsoleScreenBufferInfo(ScreenBuffers[CurrentBufferIndex], &csbi);
    dwConSize = csbi.dwSize.X * csbi.dwSize.Y;
    FillConsoleOutputCharacter(ScreenBuffers[CurrentBufferIndex],
        (TCHAR)' ',
        dwConSize,
        coordScreen,
        &cCharsWritten); //특정 문자로 채워서 지우는 것과 같은 효과
}

//Call By Reference
void RenderCharacter(const FCharacter* Target)
{
    COORD Pos;
    //Pos.X = (short)(*Target).X; 이 식은 아랫줄과 같은 의미.
    Pos.X = (short)Target->X;
    Pos.Y = (short)Target->Y;

    //콘솔 내에서 커서의 위치 결정
	SetConsoleCursorPosition(ScreenBuffers[CurrentBufferIndex], Pos);
    //실제 스크린 버퍼에 문자 출력
    WriteConsole(ScreenBuffers[CurrentBufferIndex], Target->Shape.c_str(), 1, 0, 0);

    //SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), Pos);
	//cout << Target->Shape;
}

void Present()
{
	//화면 전환을 위한 함수. 스크린 버퍼를 둘을 만들어두고, 하나는 출력용, 하나는 다음 프레임에서 사용할 버퍼로 지정.
    //이 함수는 각 스크린 간 전환을 위해 사용

    //아래 함수로 어떤 스크린 버퍼를 사용할지 지정
    SetConsoleActiveScreenBuffer(ScreenBuffers[CurrentBufferIndex]);
    //다음 프레임에서 사용할 버퍼 지정
    CurrentBufferIndex = ++CurrentBufferIndex % 2;
}

void Render()
{
    //비슷한 형태의 렌더링이 여럿 있을 때 분할해서 함수의 형태로 만들어서 재사용하는 것이 좋다.
    //분할해서 쓰면 반복문으로 바꿀 때도 편리함.

	//system("cls");

    Clear();

	for (FCharacter Player : Characters)
    {
        RenderCharacter(&Player);
    }

    Present();
}

void Init()
{
    //Player.X = 1;
    //Player.Y = 1;
    //Player.Shape = 'P';

    //Monster.X = 10;
    //Monster.Y = 10;
    //Monster.Shape = 'M';


    //이런 구조를 가질 경우, Load할 수 있다는 걸 기억하자. 파일 형태로 저장된 값을 불러와서 파싱하면 되니까.
    Characters[0].X = 1;
    Characters[0].Y = 1;
    Characters[0].Shape = "P";

    Characters[1].X = 10;
    Characters[1].Y = 10;
    Characters[1].Shape = "M";

    srand((unsigned int)time(NULL));

    //nullptr은 0과 같은 의미. NULL은 미리 0으로 define 된 값.
    //스크린 버퍼의 생성
    //_READ와 _WRITE를 비트 연산자를 이용해 둘 다 선택. 뒤에 있는 인자들은 지금은 저대로 쓰는 게 맞음. 자세한 건 설명 없을 듯. 필요하면 나중에 알아보기.
    ScreenBuffers[0] = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, nullptr, CONSOLE_TEXTMODE_BUFFER, nullptr);
    ScreenBuffers[1] = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, nullptr, CONSOLE_TEXTMODE_BUFFER, nullptr);
}

//struct UCharacterMovement {
//public:
//    float GetMaxSpeed() { return Speed; }
//    float Speed;
//};

int main()
{
    //Begin Play
    Init();

	//UCharacterMovement* MoveComp = new UCharacterMovement();
    //MoveComp->GetMaxSpeed();

	//FCharacter* Data = new FCharacter();
    //(*Data).X = 1;
    //Data->Y = 1;
    //delete Data;

    //frame
    while (bIsRunning)
    {
        Render();
        Input();
        Tick();
    }

    return 0;
}