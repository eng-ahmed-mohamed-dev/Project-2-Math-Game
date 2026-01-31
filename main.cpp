#include <iostream>
#include <cstdlib>
#include <ctime>
#include <windows.h>

  using namespace std;

enum enQuestionsLevel { Easyleve = 1, MedLevel = 2, HardLevel = 3, Mix = 4 };
enum enOperationType { Add = 1, Sub = 2, Mult = 3, Div = 4, MixOp = 5 };

struct stQuestion
{
	short Number1 = 0;
	short Number2 = 0;
	enQuestionsLevel QuestionLevel;
	enOperationType OperationType;
	short CorrectAnswer = 0;
	short PlayerAnswer = 0;
	bool AnswerResult = false;
};

struct stQuiz
{
	stQuestion QuestionList[100];
	short NumberOfQuestions = 0;
	enQuestionsLevel QuestionsLevel;
	enOperationType OpType;
	short NumberOfWrongAnswer = 0;
	short NumberOfRightAnswer = 0;
	bool IsPass = false;
};

void PlayClickSound()
{
	Beep(1200, 40);
}

short ReadHowManyQuestions()
{
	short NumberOfQuestions;

	do
	{
		cout << "How Many Questions do you want to answer ? ";
		cin >> NumberOfQuestions;
		PlayClickSound();

	} while (NumberOfQuestions < 1 || NumberOfQuestions > 100);

	return NumberOfQuestions;
}

enQuestionsLevel ReadQuestionsLevel()
{
	short QuestionsLevel = 1;

	do
	{
		cout << "Enter Questions Level [1] Easy, [2] Med, [3] Hard, [4] Mix ? ";
		cin >> QuestionsLevel;
		PlayClickSound();

	} while (QuestionsLevel < 1 || QuestionsLevel > 4);

	return (enQuestionsLevel) QuestionsLevel;
}

enOperationType ReadOpType()
{
	short OpType = 1;

	do
	{
		cout << "Enter Operation Type [1] Add, [2] Sub, [3] Mul, [4] Div, [5] Mix ? ";
		cin >> OpType;
		PlayClickSound();

	} while (OpType < 1 || OpType > 5);

	return (enOperationType) OpType;
}

short RandomNumber(short From, short To)
{
	short randNum = rand() % (To - From + 1) + From;
	return randNum;
}

enOperationType GetRandomOperationType()
{
	short Op = RandomNumber(1, 4);
	return (enOperationType) Op;
}

short SimpleCalculater(short Number1, short Number2, enOperationType OpType)
{
	switch (OpType)
	{
	case enOperationType::Add:
		return Number1 + Number2;
	case enOperationType::Sub:
		return Number1 - Number2;
	case enOperationType::Mult:
		return Number1 * Number2;
	case enOperationType::Div:
		return Number1 / Number2;
	default:
		return Number1 + Number2;
	}
}

stQuestion GenerateQuestion(enQuestionsLevel QuestionLevel, enOperationType Optype)
{
	stQuestion Question;

	if (QuestionLevel == enQuestionsLevel::Mix)
	{
		QuestionLevel = (enQuestionsLevel) RandomNumber(1, 3);
	}

	if (Optype == enOperationType::MixOp)
	{
		Optype = GetRandomOperationType();
	}

	Question.OperationType = Optype;

	switch (QuestionLevel)
	{
	case enQuestionsLevel::Easyleve:
		Question.Number1 = RandomNumber(1, 10);
		Question.Number2 = RandomNumber(1, 10);

		Question.CorrectAnswer = SimpleCalculater(Question.Number1, Question.Number2, Question.OperationType);
		Question.QuestionLevel = QuestionLevel;
		return Question;

	case enQuestionsLevel::MedLevel:
		Question.Number1 = RandomNumber(10, 50);
		Question.Number2 = RandomNumber(10, 50);

		Question.CorrectAnswer = SimpleCalculater(Question.Number1, Question.Number2, Question.OperationType);
		Question.QuestionLevel = QuestionLevel;
		return Question;

	case enQuestionsLevel::HardLevel:
		Question.Number1 = RandomNumber(50, 100);
		Question.Number2 = RandomNumber(50, 100);

		Question.CorrectAnswer = SimpleCalculater(Question.Number1, Question.Number2, Question.OperationType);
		Question.QuestionLevel = QuestionLevel;
		return Question;
	}

	return Question;
}


void GenerateQuizzQuestions(stQuiz& Quiz)
{
	for (short Question = 0; Question < Quiz.NumberOfQuestions; Question++)
	{
		Quiz.QuestionList[Question] = GenerateQuestion(Quiz.QuestionsLevel, Quiz.OpType);
	}
}

string GetOpTypeSymbol(enOperationType OpType)
{
	switch (OpType)
	{
	case enOperationType::Add:
		return "+";
	case enOperationType::Sub:
		return "-";
	case enOperationType::Mult:
		return "*";
	case enOperationType::Div:
		return "/";
	default:
		return "Mix";
	}
}

void PrintTheQuestion(stQuiz& Quiz, short QuestionNumber)
{
	cout << endl;
	cout << "Question [" << QuestionNumber + 1 << "/" << Quiz.NumberOfQuestions << "] \n\n";
	cout << Quiz.QuestionList[QuestionNumber].Number1 << endl;
	cout << Quiz.QuestionList[QuestionNumber].Number2 << " ";
	cout << GetOpTypeSymbol(Quiz.QuestionList[QuestionNumber].OperationType);
	cout << "\n_________" << endl;
}

short ReadQuestionAnswer()
{
	short Answer = 0;
	cin >> Answer;
	return Answer;
}

void PlayWinSound()
{
	Beep(900, 120);
	Beep(1100, 120);
	Beep(1300, 120);
	Beep(1600, 250);
}

void PlayLoseSound()
{
	Beep(800, 150);
	Beep(600, 150);
	Beep(400, 400);
}

void SetScreenColor(bool Right)
{
	if (Right)
	{
		system("color 2F");
		PlayWinSound();
	}
	else
	{
		system("color 4F");
		PlayLoseSound();
	}
}

void CorrectTheQuestionAnswer(stQuiz& Quiz, short QuestionNumber)
{
	if (Quiz.QuestionList[QuestionNumber].PlayerAnswer != Quiz.QuestionList[QuestionNumber].CorrectAnswer)
	{
		Quiz.QuestionList[QuestionNumber].AnswerResult = false;
		Quiz.NumberOfWrongAnswer++;

		cout << "Wrong Answer :-( \n";
		cout << "The right answer is: ";
		cout << Quiz.QuestionList[QuestionNumber].CorrectAnswer;
		cout << endl;
	}
	else
	{
		Quiz.QuestionList[QuestionNumber].AnswerResult = true;
		Quiz.NumberOfRightAnswer++;

		cout << "Right Answe :-) \n";
	}
	cout << endl;

	SetScreenColor(Quiz.QuestionList[QuestionNumber].AnswerResult);	
}

void AskAndCorrectQuestionListAnswers(stQuiz& Quiz)
{
	for (short QuestionNumber = 0; QuestionNumber < Quiz.NumberOfQuestions; QuestionNumber++)
	{
		PrintTheQuestion(Quiz, QuestionNumber);

		Quiz.QuestionList[QuestionNumber].PlayerAnswer = ReadQuestionAnswer();

		CorrectTheQuestionAnswer(Quiz, QuestionNumber);
	}

	Quiz.IsPass = (Quiz.NumberOfRightAnswer >= Quiz.NumberOfWrongAnswer);
}

string GetFinalResultsText(bool Pass)
{
	if (Pass)
		return "Pass :-)";
	else
		return "Fail :-(";
}

string GetQuestionLevelText(enQuestionsLevel QuestionLevel)
{
	string arrQuestionLevel[4] = { "Easy", "Med", "Hard", "Mix" };
	return arrQuestionLevel[QuestionLevel - 1];
}

void PrintQuizResults(stQuiz Quiz)
{
	cout << endl;
	cout << "______________________________\n\n";
	cout << "Final Results is " << GetFinalResultsText(Quiz.IsPass);
	cout << "\n______________________________\n\n";

	cout << "Number Of Questions: " << Quiz.NumberOfQuestions << endl;
	cout << "Questions Level    : " << GetQuestionLevelText(Quiz.QuestionsLevel) << endl;
	cout << "OpType             : " << GetOpTypeSymbol(Quiz.OpType) << endl;
	cout << "Number Of Right Answers: " << Quiz.NumberOfRightAnswer << endl;
	cout << "Number Of Wrong Answers: " << Quiz.NumberOfWrongAnswer << endl;
	cout << "______________________________\n";

	SetScreenColor(Quiz.IsPass);
}

void PlayMathGame()
{
	stQuiz Quiz;

	Quiz.NumberOfQuestions = ReadHowManyQuestions();
	Quiz.QuestionsLevel = ReadQuestionsLevel();
	Quiz.OpType = ReadOpType();

	GenerateQuizzQuestions(Quiz);
	AskAndCorrectQuestionListAnswers(Quiz);
	PrintQuizResults(Quiz);
}

void ResetScreen()
{
	system("cls");
	system("color 0F");
}

void StartGame()
{
	char PlayAgain = 'Y';

	do
	{
		ResetScreen();
		PlayMathGame();

		cout << endl << "Do you want to Play again? Y/N? ";
		cin >> PlayAgain;
		PlayClickSound();

	} while (PlayAgain == 'Y' || PlayAgain == 'y');
}

int main()
{
	srand((unsigned)time(NULL));

	StartGame();

	return 0;
}