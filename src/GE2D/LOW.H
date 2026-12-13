// Header file for LOW.C


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

void EnterGameLoop (
        LOGICPROC * LogicProc,      // Procedure to call each logical frame
        void * Instance             // Instance data to pass to LogicProc
        );

void Walk (
        BODY * Body             // Body to move
        );

void DrawDialogFrame (
        uint32  XPos,       // Left edge of dialog box
        uint32  YPos,       // Top edge of dialog box
        uint32  XSize,      // Horizontal size of dialog box
        uint32  YSize       // Vertical size of dialog box
        );

void SayLineBreak ( void );

void LoadGame (
        uint8   Log         // Adventure log number
        );

double ApplyDefense (
        double Damage,          // Damage being caused
        double Defense          // Defense score of defending person
        );

