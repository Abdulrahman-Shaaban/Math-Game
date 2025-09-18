#include <iostream>
#include <cstdlib>
#include <ctime>
#include <Windows.h> // For Sleep and SetConsoleTextAttribute
using namespace std;

enum enQuestionsLevel { EasyLevel = 1, MedLevel = 2, HardLevel = 3, Mix = 4 };
enum enOperationType { Add = 1, Sub = 2, Mul = 3, Div = 4, MixOp = 5 };

int RandomNumber(int From, int To) {
    int randNum = rand() % (To - From + 1) + From;
    return randNum;
}

string GetOpTypeSymbol(enOperationType OpType) {
    switch (OpType) {
    case Add: return "+";
    case Sub: return "-";
    case Mul: return "x";
    case Div: return "/";
    default:  return "?";
    }
}

enOperationType GetRandomOperationType() {
    return (enOperationType)RandomNumber(1, 4);
}

// Green for correct and Red for wrong (full background)
void SetScreenColor(bool Right) {
    if (Right)
        system("color 2F");  // Green background 
    else {
        system("color 4F");  // Red background 
        cout << "\a";        // Beep sound
    }
}

int SimpleCalculate(int Number1, int Number2, enOperationType OpType) {
    switch (OpType) {
    case Add: return Number1 + Number2;
    case Sub: return Number1 - Number2;
    case Mul: return Number1 * Number2;
    case Div: return (Number2 != 0) ? (Number1 / Number2) : 0; // Avoid division by zero
    default:  return Number1 + Number2;
    }
}

struct stQuestion {
    int Number1 = 0;
    int Number2 = 0;
    enOperationType OperationType;
    enQuestionsLevel QuestionLevel;
    int CorrectAnswer = 0;
    int PlayerAnswer = 0;
    bool AnswerResult = false;
};

struct stQuizz {
    stQuestion QuestionList[100];
    short NumberOfQuestions;
    enQuestionsLevel QuestionsLevel;
    enOperationType OpType;
    short NumberOfWrongAnswers = 0;
    short NumberOfRightAnswers = 0;
    bool isPass = false;
};

stQuestion GenerateQuestion(enQuestionsLevel QuestionLevel, enOperationType OpType) {
    stQuestion Question;

    if (QuestionLevel == Mix)
        QuestionLevel = (enQuestionsLevel)RandomNumber(1, 3);

    if (OpType == MixOp)
        OpType = GetRandomOperationType();

    Question.OperationType = OpType;

    switch (QuestionLevel) {
    case EasyLevel:
        Question.Number1 = RandomNumber(1, 10);
        Question.Number2 = RandomNumber(1, 10);
        break;
    case MedLevel:
        Question.Number1 = RandomNumber(10, 50);
        Question.Number2 = RandomNumber(10, 50);
        break;
    case HardLevel:
        Question.Number1 = RandomNumber(50, 100);
        Question.Number2 = RandomNumber(50, 100);
        break;
    }

    Question.CorrectAnswer = SimpleCalculate(Question.Number1, Question.Number2, Question.OperationType);
    Question.QuestionLevel = QuestionLevel;

    return Question;
}

void AskAndCorrectQuestionListAnswers(stQuizz& Quizz) {
    for (short QuestionNumber = 0; QuestionNumber < Quizz.NumberOfQuestions; QuestionNumber++) {

        cout << "\nQuestion [" << QuestionNumber + 1 << "/" << Quizz.NumberOfQuestions << "]\n";
        cout << Quizz.QuestionList[QuestionNumber].Number1 << " "
            << GetOpTypeSymbol(Quizz.QuestionList[QuestionNumber].OperationType) << " "
            << Quizz.QuestionList[QuestionNumber].Number2 << " = ";

        cin >> Quizz.QuestionList[QuestionNumber].PlayerAnswer;

        if (Quizz.QuestionList[QuestionNumber].PlayerAnswer == Quizz.QuestionList[QuestionNumber].CorrectAnswer) {
            SetScreenColor(true);
            cout << "Correct!\n";
            Quizz.NumberOfRightAnswers++;
        }
        else {
            SetScreenColor(false);
            cout << "Wrong! Correct Answer: " << Quizz.QuestionList[QuestionNumber].CorrectAnswer << endl;
            Quizz.NumberOfWrongAnswers++;
        }

        // Keep the color for a second
        Sleep(1000);
        // Reset color back to normal after a second
        system("color 07");
    }

    Quizz.isPass = (Quizz.NumberOfRightAnswers >= Quizz.NumberOfWrongAnswers);
}

void PrintFancyResult(stQuizz& Quizz) {
    string line(40, '*');
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    // Default color
    const WORD normalColor = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;

    cout << "\n";

    if (Quizz.isPass) {
        // Stars on top in green
        SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        cout << line << "\n";

        // Success text in green
        SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        cout << "*** YOU PASSED THE QUIZ ***\n";

        // Right/Wrong line in green
        SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        cout << "Right Answers: " << Quizz.NumberOfRightAnswers
            << " | Wrong Answers: " << Quizz.NumberOfWrongAnswers << "\n";

        // Stars at the bottom in green
        SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        cout << line << "\n";

        // Reset color back to normal
        SetConsoleTextAttribute(hConsole, normalColor);
    }
    else {
        cout << "\a";

        // Stars on top in red
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_INTENSITY);
        cout << line << "\n";

        // Failure text in red
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_INTENSITY);
        cout << "*** YOU FAILED THE QUIZ ***\n";

        // Right/Wrong line in red
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_INTENSITY);
        cout << "Right Answers: " << Quizz.NumberOfRightAnswers
            << " | Wrong Answers: " << Quizz.NumberOfWrongAnswers << "\n";

        // Stars at the bottom in red
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_INTENSITY);
        cout << line << "\n";

        // Reset color back to normal
        SetConsoleTextAttribute(hConsole, normalColor);
    }
}

void PlayMathGame()
{
    stQuizz Quizz;

    cout << "Enter number of questions: ";
    cin >> Quizz.NumberOfQuestions;

    cout << "\nChoose Difficulty Level: [1]Easy [2]Medium [3]Hard [4]Mix : ";
    int levelChoice;
    cin >> levelChoice;
    Quizz.QuestionsLevel = (enQuestionsLevel)levelChoice;

    cout << "\nChoose Operation: [1]Add [2]Sub [3]Mul [4]Div [5]Mix : ";
    int opChoice;
    cin >> opChoice;
    Quizz.OpType = (enOperationType)opChoice;

    for (short QuestionNumber = 0; QuestionNumber < Quizz.NumberOfQuestions; QuestionNumber++) {
        Quizz.QuestionList[QuestionNumber] = GenerateQuestion(Quizz.QuestionsLevel, Quizz.OpType);
    }

    AskAndCorrectQuestionListAnswers(Quizz);
    PrintFancyResult(Quizz);
}

int main() {
    srand((unsigned)time(NULL));
    PlayMathGame();
    return 0;
}



