// project2.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;
enum enOreationTyp { add = 1, sub = 2, mult = 3, divide = 4, Mix = 5 };
enum enQLevel{easy=1,med=2,hard=3,mix=4};
//enum enResult{right=1,wrong=2};
struct stRoundInfo
{
	int Number1;
	int Number2;
	int QuestionNum;
	enOreationTyp Operation;
	enQLevel Level;
	bool CompResult;
	float Result;
	string OperatorName;
	string LevelName;
};
struct stGameInfo
{
	short QNum;
	enOreationTyp Typ;
	string OpName;
	string LevName;
	enQLevel lEVEL;
	short RightAnswers;
	short WrongAnswers;
};

enQLevel ReadTheLevel()
{
	int NumLevel=0;
	do {
		cout << "Enter Questions Level [1] Easy, [2] Med,[3] Hard,[4] Mix?";
		cin >> NumLevel;
	} while (NumLevel < 1 || NumLevel>4);
	return(enQLevel)NumLevel;
}
enOreationTyp ReadTheOreator()
{
	int OpreatorTyp = 0;
	do {
		cout << "Enter Operation Typ [1] Add, [2] Sub,[3] Mult,[4] Div,[5] Mix?";
		cin >> OpreatorTyp;
	} while (OpreatorTyp < 1 || OpreatorTyp>5);
	return(enOreationTyp)OpreatorTyp;
}

int ReadNumber(string Message)
{
	int Number = 0;
	do {
		cout << Message << endl;
		cin >> Number;
	} while (Number < 0);
	return Number;
}
int Random(int From, int To)
{
	int ran = rand() % (To - From + 1) + From;
	return ran;
}
int FillNum(enQLevel Level)
{
	switch (Level)
	{
	case easy:
		return Random(1, 10);

		break;
	case med:
		return Random(10, 50);
		break;
	case hard:
		return Random(10, 100);
		break;
	case mix:
		return Random(1, 100);
		break;
	default:
		return Random(1, 100);
		break;
	}
} 
float DoTheOpreators(int Num1, int Num2, enOreationTyp Typ)
{
	float Result = 0;

	switch (Typ)
	{
	case add:
		return  Num1 + Num2;
		break;
	case sub:
		return   Num1 - Num2;
		break;
	case mult:
		return   Num1 * Num2;
		break;
	case divide:
		return  (float)Num1 / Num2;
		break;
	case Mix:
	{
		int RandomOp = Random(1, 4);
		return DoTheOpreators(Num1, Num2, (enOreationTyp)RandomOp);
	}
	break;
	default:
		return 0;
		break;
	}
}
string ChoiseName(enOreationTyp Typ)
{
	string ArrOperator[5]= { "+","-","*","/","Mix"};

	return ArrOperator[Typ - 1];
}
string Choise2Name(enQLevel lEVEL)
{
	string ArrLevel[4] = { "Easy","Med","Hard","Mix" };

	return ArrLevel[lEVEL - 1];
}
float ReadUserAnswer(stRoundInfo Round)
{
	float UserAnswer = 0;
	cout << Round.Number1 << endl;
	cout << Round.Number2;
	cout << Round.OperatorName << endl;
	cout << "--------------\n";
	cin >> UserAnswer;
	return UserAnswer;
}
bool CheckAnswer(stRoundInfo Round)
{

	if (ReadUserAnswer(Round) == Round.Result)
	{
		return true;
	}
	else {
		return false;
	}
}
void TitelGameOver(short RightAnswer, short WrongAnswer)
{
	if (RightAnswer >= WrongAnswer)
	{
		cout << "\n\n-------------------------\n\n";
		cout << " Final Result is Pass :-) ";
		cout << "\n\n-------------------------\n\n";
	}
	else
	{
		cout << "\n\n-------------------------\n\n";
		cout << " Final Result is Fail :-) ";
		cout << "\n\n-------------------------\n\n";
	}
}


void FinalResult(stGameInfo Game)
{
	cout << "Number of Questions:" << Game.QNum << endl;
	cout << "Questions Level    :" << Game.LevName << endl;
	cout << "Opreation Typ      :"<< Game.OpName << endl;
	cout << "Number of Right Answer :" << Game.RightAnswers << endl;
	cout << "Number of Wrong Answer :" << Game.WrongAnswers << endl;
	cout << "-------------------------\n";
}			
enOreationTyp Getreations(enOreationTyp Operations)
{
	if (Operations == Mix)
	{
		return (enOreationTyp)Random(1, 4);
	}
	else
	{
		return Operations;
	}

}
stRoundInfo RoundInfo(short QuestionNum,enQLevel LEVEL,enOreationTyp OP)
{
	stRoundInfo Round;
	
	
		Round.QuestionNum = QuestionNum;
		Round.Level = LEVEL;
		Round.Operation = Getreations(OP);
		Round.Number1 = FillNum(Round.Level);
		Round.Number2 = FillNum(Round.Level);
		Round.Result = DoTheOpreators(Round.Number1, Round.Number2, Round.Operation);
		Round.OperatorName = ChoiseName(Round.Operation);
		Round.LevelName = Choise2Name(Round.Level);
		Round.CompResult = CheckAnswer(Round);
		if (Round.CompResult)
		{
			system("color 2f");
			cout << "Right Answer :-)\n\n";
		}
		else
		{
			system("color 4f");
				cout << "Wrong Answer :-(\n";
				cout << "The Right Answer is: " << Round.Result<<endl;

		}
		return Round;
		
	
}
void PlayGame(short HowManyQuestion)
{
	stGameInfo Game;
	Game.lEVEL = ReadTheLevel();
	Game.Typ =ReadTheOreator();
	Game.OpName = ChoiseName(Game.Typ);
	Game.LevName = Choise2Name(Game.lEVEL);
	stRoundInfo Round;
	Game.QNum = HowManyQuestion;
	Game.RightAnswers = 0;
	Game.WrongAnswers = 0;
	for (int i = 1; i <= HowManyQuestion; i++)
	{
		cout << "Question [" << i << "/" << HowManyQuestion << "]\n";
		Round = RoundInfo(i, Game.lEVEL, Game.Typ);
		if (Round.CompResult)
		{
			Game.RightAnswers++;
		}
		else {
			Game.WrongAnswers++;
		}
	}
	TitelGameOver(Game.RightAnswers, Game.WrongAnswers);
	FinalResult(Game);

}

void ResetGame()
{
	system("cls");
	system("color 0f");
}
void StartGame()
{
	char PlayAgain = 'Y';
	do
	{
		ResetGame();
		PlayGame(ReadNumber("Please Enter howMany question do you want?"));
		cout << "\n Do you wnt to Play Again?(Y/N):";
		cin >> PlayAgain;
	} while (PlayAgain == 'y' || PlayAgain == 'Y');

}



int main()
{
	srand((unsigned)time(NULL));
	StartGame();

}

