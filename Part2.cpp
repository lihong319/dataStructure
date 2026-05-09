#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <limits>
#include <cctype>
#include <cmath>
#include <ios>

using namespace std;

#define MAX_REG        100
#define SESSION_SIZE   5
#define MAX            100
#define MAX_LOG        10
#define MAX_AT_RISK    50

// ================= Task 1 =================

struct Learner {
    int id;
    string name;
};

class RegistrationQueue {
private:
    Learner queue[MAX_REG];
    int front, rear;

public:
    RegistrationQueue() {
        front = -1;
        rear = -1;
    }

    bool isEmpty() {
        return (front == -1 || front > rear);
    }

    bool isFull() {
        return (rear == MAX_REG - 1);
    }

    void enqueue(Learner l) {
        if (isFull()) {
            cout << "Registration list is full!\n";
            return;
        }

        if (front == -1)
            front = 0;

        rear++;
        queue[rear] = l;

        cout << "Learner registered successfully.\n";
    }

    Learner dequeue() {
        Learner emptyLearner;
        emptyLearner.id = -1;

        if (isEmpty()) {
            cout << "No learners in registration list.\n";
            return emptyLearner;
        }

        Learner l = queue[front];
        front++;

        return l;
    }

    void display() {
        if (isEmpty()) {
            cout << "Registration list is empty.\n";
            return;
        }

        cout << "\n--- Registration List ---\n";
        for (int i = front; i <= rear; i++) {
            cout << "ID: " << queue[i].id 
                 << " | Name: " << queue[i].name << endl;
        }
    }
};

class SessionQueue {
private:
    Learner queue[SESSION_SIZE];
    int front, rear;

public:
    SessionQueue() {
        front = -1;
        rear = -1;
    }

    bool isEmpty() {
        return (front == -1);
    }

    bool isFull() {
        return ((rear + 1) % SESSION_SIZE == front);
    }

    void enqueue(Learner l) {
        if (isFull()) {
            cout << "Session is full! Please wait.\n";
            return;
        }

        if (isEmpty()) {
            front = rear = 0;
        } else {
            rear = (rear + 1) % SESSION_SIZE;
        }

        queue[rear] = l;
        cout << "Learner moved to session successfully.\n";
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Session is empty.\n";
            return;
        }

        cout << "Learner exited session: "
             << queue[front].name << endl;

        if (front == rear) {
            front = rear = -1;
        } else {
            front = (front + 1) % SESSION_SIZE;
        }
    }

    void display() {
        if (isEmpty()) {
            cout << "Session is empty.\n";
            return;
        }

        cout << "\n--- Active Session ---\n";

        int i = front;
        while (true) {
            cout << "ID: " << queue[i].id
                 << " | Name: " << queue[i].name << endl;

            if (i == rear)
                break;

            i = (i + 1) % SESSION_SIZE;
        }
    }
};

// ================= Task 2 =================

struct Activity {
    int activityID;
    string topic;
    string difficulty;
    int score;

    Activity() {
        activityID = 0;
        topic = "";
        difficulty = "";
        score = 0;
    }
};

class ActivityStack {
private:
    Activity stack[MAX];
    int top;

public:
    ActivityStack() {
        top = -1;
    }

    bool isEmpty() {
        return (top == -1);
    }

    bool isFull() {
        return (top == MAX - 1);
    }

    bool push(Activity activity) {
        if (isFull())
            return false;

        stack[++top] = activity;
        return true;
    }

    bool pop(Activity &activity) {
        if (isEmpty())
            return false;

        activity = stack[top--];
        return true;
    }

    bool peek(Activity &activity) {
        if (isEmpty())
            return false;

        activity = stack[top];
        return true;
    }

    void clear() {
        top = -1;
    }

    void display() {
        if (isEmpty()) {
            cout << "No activities recorded.\n";
            return;
        }

        cout << "\n---- Activity History ----\n";
        for (int i = top; i >= 0; i--) {
            cout << "ID: " << stack[i].activityID
                 << " | Topic: " << stack[i].topic
                 << " | Difficulty: " << stack[i].difficulty
                 << " | Score: " << stack[i].score << endl;
        }
    }
};

class ActivityLogger {
public:
    void logActivity(Activity activity) {
        cout << "Activity sent to logging system successfully.\n";
    }
};

class ActivityNavigationSystem {
private:
    ActivityStack completedStack;
    ActivityStack redoStack;
    ActivityLogger logger;
    int nextActivityID;

public:

    ActivityNavigationSystem() {
        nextActivityID = 1;
    }

    void completeActivity() {
        Activity activity;
        string difficultyInput;

        activity.activityID = nextActivityID++;
        cout << "\nActivity ID automatically assigned: "
             << activity.activityID << endl;

        cout << "Enter Topic: ";
        cin >> activity.topic;

        while (true) {
            cout << "Enter Difficulty (Easy/Medium/Hard): ";
            cin >> difficultyInput;

            for (int i = 0; i < difficultyInput.length(); i++) {
                if (i == 0)
                    difficultyInput[i] = toupper(difficultyInput[i]);
                else
                    difficultyInput[i] = tolower(difficultyInput[i]);
            }

            if (difficultyInput == "Easy" ||
                difficultyInput == "Medium" ||
                difficultyInput == "Hard") {
                activity.difficulty = difficultyInput;
                break;
            } else {
                cout << "Invalid difficulty! Only Easy, Medium, or Hard allowed.\n";
            }
        }

        while (true) {
            cout << "Enter Score (integer only): ";
            cin >> activity.score;

            if (cin.fail()) {
                cout << "Invalid input! Please enter a valid integer.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            } else {
                break;
            }
        }

        if (completedStack.push(activity)) {
            redoStack.clear();
            logger.logActivity(activity);
            cout << "Activity completed successfully.\n";
        } else {
            cout << "Stack Overflow! Cannot store more activities.\n";
            nextActivityID--;
        }
    }

    void undoActivity() {
        Activity activity;

        if (completedStack.pop(activity)) {
            redoStack.push(activity);
            cout << "Undo successful. Returned to previous activity.\n";
        } else {
            cout << "No activity to go back to.\n";
        }
    }

    void redoActivity() {
        Activity activity;

        if (redoStack.pop(activity)) {
            completedStack.push(activity);
            cout << "Redo successful.\n";
        } else {
            cout << "No activity to redo.\n";
        }
    }

    void showCurrentActivity() {
        Activity activity;

        if (completedStack.peek(activity)) {
            cout << "\n---- Current Activity ----\n";
            cout << "ID: " << activity.activityID
                 << " | Topic: " << activity.topic
                 << " | Difficulty: " << activity.difficulty
                 << " | Score: " << activity.score << endl;
        } else {
            cout << "No current activity.\n";
        }
    }

    void showHistory() {
        completedStack.display();
    }
};

// ================= Task 3 =================

struct ActivityLog {
    string learnerID;
    string topic;
    int score;
    string difficulty;
};

struct ActivityLogQueue {
    ActivityLog* logArray;
    int maxSize;
    int head;
    int tail;
    int currentSize;

    ActivityLogQueue(int size) {
        maxSize = size;
        logArray = new ActivityLog[maxSize];
        head = 0;
        tail = 0;
        currentSize = 0;
    }

    ~ActivityLogQueue() {
        delete[] logArray;
    }

    void addRecord(string id, string topic, int score, string difficulty) {
        ActivityLog newRecord = {id, topic, score, difficulty};

        logArray[tail] = newRecord;

        tail = (tail + 1) % maxSize;

        if (currentSize < maxSize) {
            currentSize++;
        } else {
            cout << "The New Record has exceed the maximum queue capacity !!!\n";
            cout << "Oldest Record will be replaced !!!\n";
            head = (head + 1) % maxSize;
        }

        cout << "Logged attempt for: " << id << " (Queue state: " << currentSize << "/" << maxSize << ")" << endl;
    }

    void viewAllLogs() {
        if (currentSize == 0) {
            cout << "\nThe activity log is currently empty.\n";
            return;
        }

        cout << "\n--- All Recent Activity Logs ---\n";
        cout << left << setw(15) << "Learner ID" << setw(20) << "Topic" 
             << setw(10) << "Score" << setw(15) << "Difficulty" << "\n";
        cout << "------------------------------------------------------------\n";

        for (int i = 0; i < currentSize; i++) {
            int index = (head + i) % maxSize;
            cout << left << setw(15) << logArray[index].learnerID
                 << setw(20) << logArray[index].topic
                 << setw(10) << logArray[index].score
                 << setw(15) << logArray[index].difficulty << "\n";
        }
        cout << "------------------------------------------------------------\n";
    }

    void filterByLearner(string searchID) {
        if (currentSize == 0) {
            cout << "\nThe activity log is empty.\n";
            return;
        }

        bool found = false;
        cout << "\n--- Activity Logs for Learner: " << searchID << " ---\n";
        
        for (int i = 0; i < currentSize; i++) {
            int index = (head + i) % maxSize;
            if (logArray[index].learnerID == searchID) {
                printf("- Topic: %-25s | Score: %-3d | Difficulty: %-10s\n", logArray[index].topic.c_str(), logArray[index].score, logArray[index].difficulty.c_str());
                found = true;
            }
        }

        if (!found) {
            cout << "No records found for learner ID: " << searchID << "\n";
        }
    }

    void exportToCSV(string filename) {
        if (currentSize == 0) {
            cout << "\nCannot export: The activity log is empty.\n";
            return;
        }

        ofstream outFile(filename);

        if (!outFile.is_open()) {
            cout << "\nError: Could not open file " << filename << " for writing.\n";
            return;
        }

        outFile << "LearnerID,Topic,Score,Difficulty\n";

        for (int i = 0; i < currentSize; i++) {
            int index = (head + i) % maxSize;
            outFile << logArray[index].learnerID << ","
                    << logArray[index].topic << ","
                    << logArray[index].score << ","
                    << logArray[index].difficulty << "\n";
        }

        outFile.close();
        cout << "\nSuccessfully exported " << currentSize << " records to " << filename << "\n";
    }
};

void storeNewRecord(ActivityLogQueue& log) {
    string id, topic, difficulty;
    int score;

    cout << "\n--- Add New Activity Log ---\n";

    cout << "Enter Learner ID (e.g L001): ";
    cin >> id;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Topic: ";
    getline(cin, topic);

    cout << "Enter Score: ";
    cin >> score;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter difficulty: ";
    getline(cin, difficulty);

    log.addRecord(id, topic, score, difficulty);
}

void filterSpecificRecord(ActivityLogQueue& log) {
    string id;
    cout << "\n--- Filter Logs for Specific Learner ---\n";
    cout << "Enter Learner ID: ";
    cin >> id;
    log.filterByLearner(id);
}

// ================= Task 4 =================

// Node for the doubly linked list
// Each node holds one at-risk learner's data
struct Node {
    string learnerID;
    int    totalScore;
    int    totalAttempts;
    int    failedAttempts;  // score < 50
    int    riskScore;       // failedAttempts * 10 + (100 - avgScore)
    string recommendation;
    Node*  prev;
    Node*  next;
};


class AtRiskList {
private:
    Node* head;
    Node* tail;

public:
    AtRiskList() {
        head = NULL;
        tail = NULL;
    }

    ~AtRiskList() {
        Node* curr = head;
        while (curr != NULL) {
            Node* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }

    bool isEmpty() {
        return head == NULL;
    }

 
    void insert(string id, int totalScore, int totalAttempts, int failedAttempts, string rec) {
        Node* newNode       = new Node();
        newNode->learnerID      = id;
        newNode->totalScore     = totalScore;
        newNode->totalAttempts  = totalAttempts;
        newNode->failedAttempts = failedAttempts;
        newNode->riskScore      = (failedAttempts * 10) + (100 - (totalScore / totalAttempts));
        newNode->recommendation = rec;
        newNode->prev           = NULL;
        newNode->next           = NULL;

      
        if (isEmpty()) {
            head = tail = newNode;
            return;
        }


        Node* curr = head;
        while (curr != NULL && curr->riskScore >= newNode->riskScore) {
            curr = curr->next;
        }

        if (curr == NULL) {
            // Insert at the tail
            newNode->prev = tail;
            tail->next    = newNode;
            tail          = newNode;
        } else if (curr->prev == NULL) {
            // Insert at the head
            newNode->next = head;
            head->prev    = newNode;
            head          = newNode;
        } else {
            // Insert in the middle
            newNode->prev       = curr->prev;
            newNode->next       = curr;
            curr->prev->next    = newNode;
            curr->prev          = newNode;
        }
    }

    void displayAll() {
        if (isEmpty()) {
            cout << "No at-risk learners found.\n";
            return;
        }

        cout << "\n--- At-Risk Learner Report (Highest Risk First) ---\n";
        Node* curr = head;
        while (curr != NULL) {
            int avg = curr->totalScore / curr->totalAttempts;
            cout << "Learner   : " << curr->learnerID << "\n";
            cout << "Avg Score : " << avg << "\n";
            cout << "Failed    : " << curr->failedAttempts << " attempt(s)\n";
            cout << "Risk Score: " << curr->riskScore << "\n";
            cout << "Action    : " << curr->recommendation << "\n";
            cout << "-----------------------------\n";
            curr = curr->next;
        }
    }

    void exportToCSV(string filename) {
        if (isEmpty()) {
            cout << "No data to export.\n";
            return;
        }

        ofstream f(filename);
        if (!f.is_open()) {
            cout << "Cannot open file.\n";
            return;
        }

        f << "LearnerID,AvgScore,FailedAttempts,RiskScore,Recommendation\n";
        Node* curr = head;
        while (curr != NULL) {
            int avg = curr->totalScore / curr->totalAttempts;
            f << curr->learnerID << "," << avg << "," << curr->failedAttempts << "," << curr->riskScore << "," << curr->recommendation << "\n";
            curr = curr->next;
        }

        f.close();
        cout << "At-risk report exported to " << filename << "\n";
    }
};

// Read the activity log, group by learner, compute risk, fill the doubly linked list
AtRiskList buildRiskList(ActivityLogQueue& log) {
    string ids[MAX_AT_RISK];
    int    totalScore[MAX_AT_RISK];
    int    totalAttempts[MAX_AT_RISK];
    int    failedAttempts[MAX_AT_RISK];
    int    numLearners = 0;

    for (int i = 0; i < MAX_AT_RISK; i++) {
        totalScore[i] = 0;
        totalAttempts[i] = 0;
        failedAttempts[i] = 0;
    }

    // Loop through all log records
    for (int i = 0; i < log.currentSize; i++) {
        int    idx = (log.head + i) % log.maxSize;
        string lid = log.logArray[idx].learnerID;
        int    sc  = log.logArray[idx].score;

        // Find learner slot, create one if not found
        int li = -1;
        for (int j = 0; j < numLearners; j++)
            if (ids[j] == lid) { li = j; break; }
        if (li == -1) {
            li = numLearners++;
            ids[li] = lid;
        }

        totalScore[li] += sc;
        totalAttempts[li]++;
        if (sc < 50) failedAttempts[li]++;
    }

    AtRiskList list;

    for (int i = 0; i < numLearners; i++) {
        int avg = totalScore[i] / totalAttempts[i];

        string rec;
        if (avg < 40)
            rec = "Urgent: redo failed topics from the beginning.";
        else if (avg < 60)
            rec = "Repeat recent topics with easier activities.";
        else if (failedAttempts[i] > 0)
            rec = "Review topics with failed attempts.";
        else
            rec = "Good progress - try harder challenges!";

        list.insert(ids[i], totalScore[i], totalAttempts[i], failedAttempts[i], rec);
    }

    return list;
}

void runTask4Menu(ActivityLogQueue& log) {
    int choice;
    do {
        cout << "\n====== TASK 4: At-Risk Learner Priority ======\n";
        cout << "1. Display All At-Risk Learners\n";
        cout << "2. Export At-Risk Report to CSV\n";
        cout << "0. Back to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input.\n";
            continue;
        }

        AtRiskList list = buildRiskList(log);

        if (choice == 1) {
            list.displayAll();
        } else if (choice == 2) {
            list.exportToCSV("at_risk_report.csv");
        }

    } while (choice != 0);
}

// ================= Main =================

int main() {
    RegistrationQueue        registration;
    SessionQueue             session;
    ActivityNavigationSystem navSystem;
    ActivityLogQueue         actLog(MAX_LOG);

    // Pre-load demo data for Task 3 & 4
    actLog.addRecord("L001", "Data Structures", 85, "Medium");
    actLog.addRecord("L002", "Algorithms",       90, "Hard");
    actLog.addRecord("L001", "OOP Concepts",     78, "Medium");
    actLog.addRecord("L003", "Database Design",  95, "Easy");
    actLog.addRecord("L004", "Networking",        60, "Hard");
    actLog.addRecord("L001", "Data Science",      95, "Hard");
    actLog.addRecord("L002", "AI Method",         10, "Easy");
    actLog.addRecord("L003", "Assembly",          15, "Medium");
    actLog.addRecord("L004", "Data Analytics",   70, "Easy");

    int choice;

    do {
        cout << "\n===== PLAPS - Combined System =====\n";
        cout << "--- Task 1: Learner Registration & Session ---\n";
        cout << "1. Register Learner\n";
        cout << "2. Move Learner to Session\n";
        cout << "3. Exit Learner from Session\n";
        cout << "4. Display Registration List\n";
        cout << "5. Display Active Session\n";
        cout << "--- Task 2: Activity Navigation ---\n";
        cout << "6. Complete New Activity\n";
        cout << "7. Go Back (Undo)\n";
        cout << "8. Redo Activity\n";
        cout << "9. Show Current Activity\n";
        cout << "10. Show Activity History\n";
        cout << "--- Task 3: Recent Activity Logging ---\n";
        cout << "11. Add New Activity Log\n";
        cout << "12. View All Current Activity Logs\n";
        cout << "13. Filter Logs for Specific Learner\n";
        cout << "14. Export Activity Logs to CSV\n";
        cout << "--- Task 4: At-Risk Learner Priority ---\n";
        cout << "15. At-Risk Learner Menu\n";
        cout << "---\n";
        cout << "0. Exit\n";
        cout << "Please Enter Your Choice: ";
        cin >> choice;

        if (cin.fail()) {
            cout << "[ERROR] Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        // Task 1
        if (choice == 1) {
            Learner l;
            cout << "Enter Learner ID: ";
            cin >> l.id;
            cout << "Enter Learner Name: ";
            cin >> l.name;
            registration.enqueue(l);
        }
        else if (choice == 2) {
            Learner l = registration.dequeue();
            if (l.id != -1)
                session.enqueue(l);
        }
        else if (choice == 3) {
            session.dequeue();
        }
        else if (choice == 4) {
            registration.display();
        }
        else if (choice == 5) {
            session.display();
        }

        // Task 2
        else if (choice == 6) {
            navSystem.completeActivity();
        }
        else if (choice == 7) {
            navSystem.undoActivity();
        }
        else if (choice == 8) {
            navSystem.redoActivity();
        }
        else if (choice == 9) {
            navSystem.showCurrentActivity();
        }
        else if (choice == 10) {
            navSystem.showHistory();
        }

        // Task 3
        else if (choice == 11) {
            storeNewRecord(actLog);
        }
        else if (choice == 12) {
            actLog.viewAllLogs();
        }
        else if (choice == 13) {
            filterSpecificRecord(actLog);
        }
        else if (choice == 14) {
            actLog.exportToCSV("activity_logs.csv");
        }

        // Task 4
        else if (choice == 15) {
            runTask4Menu(actLog);
        }

        else if (choice != 0) {
            cout << "Choice Invalid\n";
        }

    } while (choice != 0);

    cout << "Exit\n";
    return 0;
}