/*
Name: Abdalfatah Marwan Dawoud
ID: 1231540
Section 1
Dr. Ala Hashesh
*/



#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>


typedef struct courseNode *CourseNode;

struct courseNode
{
    char courseCode[64];
    char courseTitle[128];
    int  creditHours;
    char semester[64];
    CourseNode next;
};

typedef struct AVLnode *AVLNode;

struct AVLnode
{
    int element;
    char name[128];
    char major[128];
    CourseNode courses;
    AVLNode Left;
    AVLNode Right;
    int Height;
};

typedef struct hashEntry *HashEntry;
struct hashEntry
{
    char state[10];
    char name[128];
    int id;
    char major[128];
    CourseNode courses;
};

typedef struct hashTable *HashTable;
struct hashTable
{
    int TableSize;
    HashEntry *Cells;
};
HashTable insertHash(HashTable H,
                     char name[], int id, char major[],
                     char courseCode[], char courseTitle[],
                     int credit, char semester[]);


// Returns the maximum value between two integers
int Max(int Lhs, int Rhs)
{
    return Lhs > Rhs ? Lhs : Rhs;
}

// Returns the height of the AVL node
int Height(AVLNode P)
{
    if (P == NULL)
        return -1;
    return P->Height;
}

CourseNode CreateCourse(char code[], char title[], int credit, char semester[])
{
    CourseNode newCourse = (CourseNode)malloc(sizeof(struct courseNode));
    if (newCourse == NULL)
    {
        printf("Out of space!!!\n");
        return NULL;
    }
    strcpy(newCourse->courseCode, code);
    strcpy(newCourse->courseTitle, title);
    newCourse->creditHours = credit;
    strcpy(newCourse->semester, semester);
    newCourse->next = NULL;
    return newCourse;
}


int isCourseExists(CourseNode head, char code[], char semester[])
{
    while (head!=NULL)
    {
        if (strcmp(head->courseCode, code) == 0 &&
                strcmp(head->semester, semester) == 0)
            return 1;

        head = head->next;
    }
    return 0;
}

int findCourseInfoInAVL(AVLNode T, char code[], char outTitle[], int *outCredit)
{
    if (!T)
        return 0;

    if (findCourseInfoInAVL(T->Left, code, outTitle, outCredit))
        return 1;

    CourseNode c = T->courses;
    while (c)
    {
        if (strcmp(c->courseCode, code) == 0)
        {
            strcpy(outTitle, c->courseTitle);
            *outCredit = c->creditHours;
            return 1;
        }
        c = c->next;
    }


    return findCourseInfoInAVL(T->Right, code, outTitle, outCredit);
}


void addNewCourse(CourseNode *head, char code[], char title[], int credit, char semester[])
{
    if (isCourseExists(*head, code, semester)){
             printf("Course %s already exists in semester %s. Not added.\n",
               code, semester);
        return;
    }

    CourseNode newCourse = CreateCourse(code, title, credit, semester);
    newCourse->next = *head;
    *head = newCourse;
}

int deleteCourse(CourseNode *head, char code[], char semester[])
{
    CourseNode cur = *head;
    CourseNode prev = NULL;


    while (cur)
    {
        // Check if  match
        if (strcmp(cur->courseCode, code) == 0 &&
                strcmp(cur->semester, semester) == 0)
        {
            //  delete from  middle or last node
            if (prev)
                prev->next = cur->next;
            else
                *head = cur->next;


            free(cur);
            return 1;
        }

        prev = cur;
        cur = cur->next;
    }

    return 0;   // Course not found
}



void freeCourses(CourseNode head)
{
    while (head!=NULL)
    {
        CourseNode tmp = head;
        head = head->next;
        free(tmp);
    }
}

void PrintCourses(CourseNode head)
{
    while (head)
    {
        printf("%-10s | %-25s | %-6d | %-10s\n",
               head->courseCode,
               head->courseTitle,
               head->creditHours,
               head->semester);
        head = head->next;
    }
}
AVLNode SingleRotateWithLeft(AVLNode K2)
{
    AVLNode K1 = K2->Left;

    K2->Left = K1->Right;
    K1->Right = K2;

    K2->Height = Max(Height(K2->Left), Height(K2->Right)) + 1;
    K1->Height = Max(Height(K1->Left), K2->Height) + 1;

    return K1;
}

AVLNode SingleRotateWithRight(AVLNode K1)
{
    AVLNode K2 = K1->Right;

    K1->Right = K2->Left;
    K2->Left = K1;

    K1->Height = Max(Height(K1->Left), Height(K1->Right)) + 1;
    K2->Height = Max(Height(K2->Right), K1->Height) + 1;

    return K2;
}

AVLNode DoubleRotateWithLeft(AVLNode K3)
{
    K3->Left = SingleRotateWithRight(K3->Left);
    return SingleRotateWithLeft(K3);
}

AVLNode DoubleRotateWithRight(AVLNode K1)
{
    K1->Right = SingleRotateWithLeft(K1->Right);
    return SingleRotateWithRight(K1);
}



AVLNode MakeEmpty(AVLNode T)
{
    if (T != NULL)
    {
        MakeEmpty(T->Left);
        MakeEmpty(T->Right);
        freeCourses(T->courses);
        free(T);
    }
    return NULL;
}

AVLNode FindByID(int X, AVLNode T)
{
    if (T == NULL)
        return NULL;
    if (X < T->element)
        return FindByID(X, T->Left);
    else if (X > T->element)
        return FindByID(X, T->Right);
    else return T;
}

AVLNode FindMin(AVLNode T)
{
    if (T == NULL)
        return NULL;
    else if (T->Left == NULL)
        return T;
    else
        return FindMin(T->Left);
}


AVLNode insertRegistration(char name[], int id, char major[],
                           char courseCode[], char courseTitle[],
                           int creditHours, char semester[],
                           AVLNode T)
{

    if (T == NULL)
    {
        // insert at first
        T = (AVLNode)malloc(sizeof(struct AVLnode));
        if (T == NULL)
            return NULL;


        T->element = id;
        strcpy(T->name, name);
        strcpy(T->major, major);
        T->courses = NULL;
        addNewCourse(&T->courses, courseCode, courseTitle, creditHours, semester);
        T->Height = 0;
        T->Left = T->Right = NULL;
    }
    // insert at left
    else if (id < T->element)
    {
        T->Left = insertRegistration(name, id, major, courseCode, courseTitle,
                                     creditHours, semester, T->Left);
        // check balance
        if (Height(T->Left) - Height(T->Right) == 2)
        {
            if (id < T->Left->element)
                T = SingleRotateWithLeft(T);
            else
                T = DoubleRotateWithLeft(T);
        }
    }
    else if (id > T->element)
    {
        T->Right = insertRegistration(name, id, major, courseCode, courseTitle,
                                      creditHours, semester, T->Right);

        if (Height(T->Right) - Height(T->Left) == 2)
        {
            if (id > T->Right->element)
                T = SingleRotateWithRight(T);
            else
                T = DoubleRotateWithRight(T);
        }
    }
    // the student already exist
    else
    {
        addNewCourse(&T->courses, courseCode, courseTitle, creditHours, semester);
    }

    T->Height = Max(Height(T->Left), Height(T->Right)) + 1;
    return T;
}

// Search the AVL tree in-order(left-root-right)
void findNameMatches(AVLNode T, const char name[],
                     int *count, AVLNode *firstMatchNode,
                     int isMatches)
{
    if (!T)
        return;

    findNameMatches(T->Left, name, count, firstMatchNode, isMatches);

   // check if the match
    if (strcmp(T->name, name) == 0)
    {
        (*count)++;
        if (*count == 1)
            *firstMatchNode = T;

        if (isMatches)
            printf("Match -> ID: %d | Major: %s\n", T->element, T->major);
    }

    findNameMatches(T->Right, name, count, firstMatchNode, isMatches);
}


AVLNode findByNameOrAskID(AVLNode T,  char name[])
{
    int count = 0;
    AVLNode firstMatchNode = NULL;

    findNameMatches(T, name, &count, &firstMatchNode, 0);

    if (count == 0)
    {
        printf("Not found.\n");
        return NULL;
    }

    if (count == 1)
        return firstMatchNode;

    printf("Multiple students have the same name.\n");
    printf("Matches:\n");

    count = 0;
    firstMatchNode = NULL;
    findNameMatches(T, name, &count, &firstMatchNode, 1);

    printf("Please enter the student ID: ");
    char temp[64];
    if (!fgets(temp, sizeof(temp), stdin))
        return NULL;

    int id = atoi(temp);
    AVLNode s = FindByID(id, T);

    if (!s || strcmp(s->name, name) != 0)
    {
        printf("Invalid ID or ID does not match the given name.\n");
        return NULL;
    }

    return s;
}




void PrintInOrder(AVLNode T)
{
    if (T != NULL)
    {
        PrintInOrder(T->Left);
        printf("ID: %-8d | Name: %-15s | Major: %s\n", T->element, T->name, T->major);
        PrintInOrder(T->Right);
    }
}

void printStudentInfo(AVLNode student)
{
    if (student==NULL){
        return;
    }

    printf("Name : %s\n", student->name);
    printf("ID   : %d\n", student->element);
    printf("Major: %s\n", student->major);
    printf("Courses:\n");
    printf("\n%-10s | %-25s | %-6s | %-10s\n",
           "Code", "Title", "Credit", "Semester");
    printf("------------------------------------------------------------\n");
    PrintCourses(student->courses);
}


void listStudentsInSameCourse(AVLNode T, char courseCode[])
{
    if (T == NULL)
        return;

    // Traverse left
    listStudentsInSameCourse(T->Left, courseCode);

    // Check all courses of current student
    CourseNode c = T->courses;
    while (c!=NULL)
    {
        // check match
        if (strcmp(c->courseCode, courseCode) == 0)
        {
            printf("Name: %s | ID: %d | Semester: %s\n",
                   T->name, T->element, c->semester);
        }
        c = c->next;// If the student takes the course more than once
    }


    listStudentsInSameCourse(T->Right, courseCode);
}


AVLNode deleteStudentByID(int id, AVLNode T)
{
    if (T == NULL)
        return NULL;

    if (id < T->element)
    {
        T->Left = deleteStudentByID(id, T->Left);
    }
    else if (id > T->element)
    {
        T->Right = deleteStudentByID(id, T->Right);
    }
    else
    {
        if (T->Left && T->Right)// if has two children
        {
            AVLNode minRight = FindMin(T->Right);

            T->element = minRight->element;
            strcpy(T->name, minRight->name);
            strcpy(T->major, minRight->major);

            CourseNode tmp = T->courses;
            T->courses = minRight->courses;
            minRight->courses = tmp;

            T->Right = deleteStudentByID(T->element, T->Right);
        }
        else// if has 1 child or 0
        {
            AVLNode nodeToDelete = T;

            // If left child
            if (T->Left != NULL)
                T = T->Left;

            // Otherwise replace node with right child or NULL
            else
                T = T->Right;
            freeCourses(nodeToDelete->courses);
            free(nodeToDelete);
            return T;
        }

    }

    // to balance
    if (T == NULL)
        return NULL;

    T->Height = Max(Height(T->Left), Height(T->Right)) + 1;

    int balance = Height(T->Left) - Height(T->Right);

    if (balance == 2)
    {
        if (Height(T->Left->Left) >= Height(T->Left->Right))
            T = SingleRotateWithLeft(T);
        else
            T = DoubleRotateWithLeft(T);
    }
    else if (balance == -2)
    {
        if (Height(T->Right->Right) >= Height(T->Right->Left))
            T = SingleRotateWithRight(T);
        else
            T = DoubleRotateWithRight(T);
    }

    return T;
}

AVLNode deleteRegistration(int studentID, char courseCode[], char semester[], AVLNode T)
{
    // Find student node by ID
    AVLNode s = FindByID(studentID, T);
    if (s==NULL)
    {
        printf("Student ID not found.\n");
        return T;
    }


    if (deleteCourse(&s->courses, courseCode, semester)==0)
    {
        printf("Registration not found.\n");
        return T;
    }

    printf("Registration deleted.\n");

    // If no courses left, delete student node
    if (s->courses == NULL)
    {
        printf("No courses left then deleting student node.\n");
        T = deleteStudentByID(studentID, T);
    }

    return T;
}


AVLNode loadRegTxt(AVLNode T)
{
    FILE *f = fopen("reg.txt", "r");
    if (!f)
    {
        printf("Could not open reg.txt\n");
        return T;
    }

    char name[128], major[128], code[64], title[128], semester[64];
    int id, credit;

    while (fscanf(f,
                  " %127[^#]#%d#%127[^#]#%63[^#]#%127[^#]#%d#%63[^\n]",
                  name, &id, major, code, title, &credit, semester) == 7)
    {
        T = insertRegistration(name, id, major, code, title, credit, semester, T);
    }

    fclose(f);
    printf("Loaded reg.txt into AVL.\n");
    return T;
}

void saveToStudentsHashDataRec(FILE *file, AVLNode T)
{
    if (T==NULL)
        return;
    saveToStudentsHashDataRec(file, T->Left);

    CourseNode c = T->courses;
    while (c!=NULL)
    {
        fprintf(file, "%s#%d#%s#%s#%s#%d#%s\n",
                T->name, T->element, T->major,
                c->courseCode, c->courseTitle, c->creditHours, c->semester);
        c = c->next;
    }

    saveToStudentsHashDataRec(file, T->Right);
}

void saveToStudentsHashData(AVLNode T)
{
    FILE *file = fopen("students_hash.data", "w");
    if (!file)
    {
        printf("Cannot write students_hash.data\n");
        return;
    }
    saveToStudentsHashDataRec(file, T);
    fclose(file);
    printf("Saved students_hash.data\n");
}

int hash(char key[], int TableSize)
{
    int hashValue = 0;
    int i = 0;
   //sum ASCII values of all characters
    while (key[i] != '\0')
    {
        hashValue += key[i];
        i++;
    }

    return hashValue % TableSize;
}


int IsPrime(int n)
{
    if (n <= 1)
        return 0;

    for (int i = 2; i <=sqrt(n); i++)
    {
        if (n % i == 0)
            return 0;
    }
    return 1;
}


int NextPrime(int n)
{
    if (n <= 2)
        return 2;
    if (n % 2 == 0)
        n++;
    while (!IsPrime(n))
        n += 2;
    return n;
}

int findEmptyPos(HashTable H, char name[])
{
    int pos = hash(name, H->TableSize); // Initial hash index

    for (int i = 0; i < H->TableSize; i++)
    {
        HashEntry cell = H->Cells[pos];

        if (strcmp(cell->state, "EMPTY") == 0)
            return pos;

        pos = (pos + 1) % H->TableSize;
    }

    return -1;
}


HashTable initializeTable(int TableSize)
{
    HashTable H = (HashTable)malloc(sizeof(struct hashTable));
    H->TableSize = TableSize;


    H->Cells = (HashEntry*)malloc(sizeof(HashEntry) * TableSize);


     // initialize each cell
    for (int i = 0; i < TableSize; i++)
    {
        H->Cells[i] = (HashEntry)malloc(sizeof(struct hashEntry));
        strcpy(H->Cells[i]->state, "EMPTY");
        H->Cells[i]->name[0] = '\0';
        H->Cells[i]->major[0] = '\0';
        H->Cells[i]->id = 0;
        H->Cells[i]->courses = NULL;
    }

    return H;
}

void freeHashTable(HashTable H)
{
    if (H==NULL)
        return;

    for (int i = 0; i < H->TableSize; i++)
    {
        if (H->Cells[i])
        {
            if (strcmp(H->Cells[i]->state, "OCCUPIED") == 0)
            {
                freeCourses(H->Cells[i]->courses);
            }
            free(H->Cells[i]);
        }
    }
    free(H->Cells);
    free(H);
}

HashEntry findHash(HashTable H, char name[], int id)
{
    int pos = hash(name, H->TableSize);// Initial hash index

    for (int i = 0; i < H->TableSize; i++)
    {
        HashEntry cell = H->Cells[pos];

        // Stop search if an empty cell is found
        if (strcmp(cell->state, "EMPTY") == 0)
            return NULL;

       // check if match
        if (strcmp(cell->state, "OCCUPIED") == 0 &&
                strcmp(cell->name, name) == 0 &&
                cell->id == id)
        {
            return cell;
        }

        pos = (pos + 1) % H->TableSize;
    }
    return NULL;
}
int findCourseInfoInHash(HashTable H, char code[], char outTitle[], int *outCredit)
{
    if (H==NULL)
        return 0;

    for (int i = 0; i < H->TableSize; i++)
    {
        HashEntry e = H->Cells[i];
        // Skip empty or deleted
        if (strcmp(e->state, "OCCUPIED") != 0)
            continue;

        CourseNode c = e->courses;
        while (c!=NULL)
        {
            if (strcmp(c->courseCode, code) == 0)// if found
            {
                strcpy(outTitle, c->courseTitle);
                *outCredit = c->creditHours;
                return 1;
            }
            c = c->next;
        }
    }
    return 0;// not found
}

HashEntry findHashByID(HashTable H, int id)
{
    if (H==NULL)
        return NULL;

    for (int i = 0; i < H->TableSize; i++)
    {
        HashEntry cell = H->Cells[i];
        if (strcmp(cell->state, "OCCUPIED") == 0 && cell->id == id)// check match
            return cell;
    }
    return NULL;// not found
}
int printHashMatchesByName(HashTable H, char name[])
{
    if (H==NULL)
        return 0;
    int count = 0;

    for (int i = 0; i < H->TableSize; i++)
    {
        HashEntry cell = H->Cells[i];
        if (strcmp(cell->state, "OCCUPIED") == 0 &&
                strcmp(cell->name, name) == 0)
        {
            count++;
            printf("Match -> ID: %d | Major: %s\n", cell->id, cell->major);
        }
    }
    return count;
}
HashEntry findHashByNameOrAskID(HashTable H, char name[])
{
    int count = printHashMatchesByName(H, name);

    if (count == 0)
    {
        printf("Not found.\n");
        return NULL;
    }

    if (count == 1)
    {

        for (int i = 0; i < H->TableSize; i++)
        {
            HashEntry cell = H->Cells[i];
            if (strcmp(cell->state, "OCCUPIED") == 0 &&
                    strcmp(cell->name, name) == 0)
            {
                return cell;
            }
        }
        return NULL;
    }

    // if count>1
    printf("Multiple students have the same name.\n");
    printf("Please enter the student ID: ");

    char temp[64];
    if (!fgets(temp, sizeof(temp), stdin))
        return NULL;
    int id = (int)strtol(temp, NULL, 10);


    HashEntry e = findHashByID(H, id);
    if (!e || strcmp(e->name, name) != 0)
    {
        printf("Invalid ID or ID does not match the given name.\n");
        return NULL;
    }

    return e;
}

HashTable Rehash(HashTable oldH)
{
    int oldSize = oldH->TableSize;
    int newSize = NextPrime(2 * oldSize);

    HashTable newH = initializeTable(newSize);

    for (int i = 0; i < oldH->TableSize; i++)
    {
        HashEntry cell = oldH->Cells[i];
        if (strcmp(cell->state, "OCCUPIED") == 0)
        {
            CourseNode c = cell->courses;
            while (c)
            {
                newH = insertHash(newH,
                                  cell->name, cell->id, cell->major,
                                  c->courseCode, c->courseTitle,
                                  c->creditHours, c->semester);
                c = c->next;
            }
        }
    }

    freeHashTable(oldH);
    printf("Rehash done");
    return newH;
}

HashTable insertHash(HashTable H,
                     char name[], int id, char major[],
                     char courseCode[], char courseTitle[],
                     int credit, char semester[])
{

    HashEntry E = findHash(H, name, id);
    // if student already exist
    if (E)
    {
        E->id = id;
        strcpy(E->major, major);
        addNewCourse(&E->courses, courseCode, courseTitle, credit, semester);
        return H;
    }

    // Find empty position
    int pos = findEmptyPos(H, name);
    // if table is full
    if (pos == -1)
    {
        H = Rehash(H);
        pos = findEmptyPos(H, name);
    }

    HashEntry cell = H->Cells[pos];


    if (strcmp(cell->state, "EMPTY") == 0)
    {
        strcpy(cell->state, "OCCUPIED");
        strcpy(cell->name, name);
        cell->id = id;
        strcpy(cell->major, major);

        cell->courses = NULL;
        addNewCourse(&cell->courses, courseCode, courseTitle, credit, semester);
    }

    return H;
}


int deleteHash(HashTable H, char name[], int id)
{
    HashEntry E = findHash(H, name, id);
    if (E==NULL)
      return 0;

    strcpy(E->state, "DELETED");
    freeCourses(E->courses);
    E->courses = NULL;
    return 1;
}

int deleteHashByID(HashTable H, int id)
{
    HashEntry E = findHashByID(H, id);
    if (E==NULL)
        return 0;

    strcpy(E->state, "DELETED");
    freeCourses(E->courses);
    E->courses = NULL;
    return 1;
}


void printHashTable(HashTable H)
{
    if (H==NULL)
    {
        printf("Hash table is NULL\n");
        return;
    }

    printf("\n========================== HASH TABLE (size=%d) =====================================\n", H->TableSize);
    printf("   %-8s | %-10s | %-15s | %-10s | %-20s\n",
           "Index", "State", "Name", "ID", "Major");
    printf("----------------------------------------------------------\n");

    for (int i = 0; i < H->TableSize; i++)
    {
        HashEntry c = H->Cells[i];

        if (strcmp(c->state, "EMPTY") == 0)
        {
            printf("\t[%d] | %-10s\n", i, "EMPTY");
        }
        else if (strcmp(c->state, "DELETED") == 0)
        {
            printf("\t[%d] | %-10s | %-15s | %-10d | %-20s\n",
                   i, "DELETED", c->name, c->id, c->major);
        }
        else
        {
            printf("\t[%d] | %-10s | %-15s | %-10d | %-20s\n",
                   i, "OCCUPIED", c->name, c->id, c->major);
        }
    }

    printf("==============================================================================\n");
}




void printHashFunctionUsed()
{
    printf("Hash Function = ASCII sum % TableSize\n");
    printf("Collision = Linear Probing\n");
}

HashTable buildHashFromFile(HashTable H)
{
    FILE *file = fopen("students_hash.data", "r");
    if (!file)
    {
        printf("Could not open students_hash.data\n");
        return H;
    }

    char name[128], major[128], code[64], title[128], semester[64];
    int id, credit;

    while (fscanf(file,
                  " %127[^#]#%d#%127[^#]#%63[^#]#%127[^#]#%d#%63[^\n]",
                  name, &id, major, code, title, &credit, semester) == 7)
    {
        H = insertHash(H, name, id, major, code, title, credit, semester);
    }

    fclose(file);
    printf("Hash table successfully built from file.\n");
    return H;
}

void saveHashToRegTxt(HashTable H)
{
    FILE *file = fopen("reg.txt", "w");
    if (!file)
    {
        printf("Cannot write reg.txt\n");
        return;
    }

    for (int i = 0; i < H->TableSize; i++)
    {
        HashEntry cell = H->Cells[i];
        if (strcmp(cell->state, "OCCUPIED") == 0)
        {
            CourseNode c = cell->courses;
            while (c)
            {
                fprintf(file, "%s#%d#%s#%s#%s#%d#%s\n",
                        cell->name,
                        cell->id,
                        cell->major,
                        c->courseCode,
                        c->courseTitle,
                        c->creditHours,
                        c->semester);
                c = c->next;
            }
        }
    }

    fclose(file);
    printf("Hash table data successfully saved to reg.txt\n");
}
void AVLMenu(AVLNode *T)
{
    int ch;
    do
    {
        printf("\n********************************************\n");
        printf("*                AVL MENU                  *\n");
        printf("********************************************\n");
        printf("* 1. Load reg.txt into AVL                *\n");
        printf("* 2. Insert new registration              *\n");
        printf("* 3. Find student by name & update info   *\n");
        printf("* 4. List students in same course         *\n");
        printf("* 5. Delete student's registration        *\n");
        printf("* 6. Save students_hash.data              *\n");
        printf("* 7. Print AVL (In-Order)                 *\n");
        printf("* 0. Back                                 *\n");
        printf("********************************************\n");
        printf("Choose: ");

        char line[32];
        fgets(line, sizeof(line), stdin);
        ch = atoi(line);

        switch (ch)
        {
        case 1:
            *T = MakeEmpty(*T);
            *T = loadRegTxt(*T);
            break;

        case 2:
{
    char name[128], major[128], code[64], title[128], sem[64];
    char temp[32];
    int id, credit;

    printf("Student ID: ");
    fgets(temp, sizeof(temp), stdin);
    id = atoi(temp);

    AVLNode s = FindByID(id, *T);

    if (s != NULL)//if found
    {
        printf("Student already exists:\n");
        printStudentInfo(s);
        printf("\nEnter NEW course info:\n");

        printf("Course Code: ");
        fgets(code, sizeof(code), stdin);
        code[strcspn(code, "\r\n")] = '\0';


        int found = findCourseInfoInAVL(*T, code, title, &credit);

        if (found)
        {
            printf("Course found: %s, Credits: %d\n", title, credit);

        }
        else
        {
            printf("Enter new courese details:\n");

            printf("Course Title: ");
            fgets(title, sizeof(title), stdin);
            title[strcspn(title, "\r\n")] = '\0';

            printf("Credit Hours: ");
            fgets(temp, sizeof(temp), stdin);
            credit = atoi(temp);
        }

        printf("Semester: ");
        fgets(sem, sizeof(sem), stdin);
        sem[strcspn(sem, "\r\n")] = '\0';

        addNewCourse(&s->courses, code, title, credit, sem);
        printf("Course added successfully.\n");

    }
    else
    {
        // new student
        printf("Student Name: ");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\r\n")] = '\0';

        printf("Major: ");
        fgets(major, sizeof(major), stdin);
        major[strcspn(major, "\r\n")] = '\0';

        printf("Course Code: ");
        fgets(code, sizeof(code), stdin);
        code[strcspn(code, "\r\n")] = '\0';

        int found = findCourseInfoInAVL(*T, code, title, &credit);

        if (found)
        {
           printf("Course found: %s, Credits: %d\n", title, credit);
        }
        else
        {
            printf(" Enter new Course details:\n");

            printf("Course Title: ");
            fgets(title, sizeof(title), stdin);
            title[strcspn(title, "\r\n")] = '\0';

            printf("Credit Hours: ");
            fgets(temp, sizeof(temp), stdin);
            credit = atoi(temp);
        }

        printf("Semester: ");
        fgets(sem, sizeof(sem), stdin);
        sem[strcspn(sem, "\r\n")] = '\0';

        *T = insertRegistration(name, id, major, code, title, credit, sem, *T);
        printf("Inserted new Student and course.\n");
    }

    break;
}


        case 3:
        {
            char name[128], ans[16], temp[256];

            printf("Enter student name: ");
            if (!fgets(name, sizeof(name), stdin)) break;
            name[strcspn(name, "\r\n")] = '\0';

            AVLNode s  = findByNameOrAskID(*T, name);

            if (s==NULL)
            {
                printf("Not found.\n");
            }
            else
            {// if found
                printStudentInfo(s);

                printf("\nDo you want to update this student's info? (y/n): ");
                if (!fgets(ans, sizeof(ans), stdin))
                    break;
                ans[strcspn(ans, "\r\n")] = '\0';

                if (tolower((char)ans[0]) == 'y')
                {
                    int opt;

                    printf("\nUpdate Menu:\n");
                    printf("1) Update Name\n");
                    printf("2) Update Major\n");
                    printf("Choose: ");
                    if (!fgets(temp, sizeof(temp), stdin))
                        break;
                    opt = atoi(temp);

                    if (opt == 1)
                    {
                        printf("Enter new name: ");
                        if (!fgets(s->name, sizeof(s->name), stdin))
                            break;
                        s->name[strcspn(s->name, "\r\n")] = '\0';
                        printf("Name updated.\n");
                    }
                    else if (opt == 2)
                    {
                        printf("Enter new major: ");
                        if (!fgets(s->major, sizeof(s->major), stdin))
                            break;
                        s->major[strcspn(s->major, "\r\n")] = '\0';
                        printf("Major updated.\n");
                    }
                }
                else
                {
                    printf("No changes.\n");
                }
            }
            break;
        }

        case 4:
        {
            char code[64];

            printf("Enter course code: ");
            if (!fgets(code, sizeof(code), stdin))
                break;
            code[strcspn(code, "\r\n")] = '\0';

            listStudentsInSameCourse(*T, code);
            break;
        }

        case 5:
        {
            int id;
            char code[64], sem[64];
            char temp[32];

            printf("Enter student ID: ");
            fgets(temp, sizeof(temp), stdin);
            id = atoi(temp);

            printf("Enter course code: ");
            fgets(code, sizeof(code), stdin);
            code[strcspn(code, "\r\n")] = '\0';

            printf("Enter semester: ");
            fgets(sem, sizeof(sem), stdin);
            sem[strcspn(sem, "\r\n")] = '\0';

            *T = deleteRegistration(id, code, sem, *T);
            break;
        }

        case 6:
            saveToStudentsHashData(*T);
            break;

        case 7:
            PrintInOrder(*T);
            break;

        case 0:
            break;

        default:
            printf("Invalid choice.\n");
            break;
        }


    }
    while (ch != 0);
}

void HashMenu(HashTable *H)
{
    if (*H != NULL)
    {
        freeHashTable(*H);
        *H = NULL;
    }

    *H = initializeTable(3);
    *H = buildHashFromFile(*H);

    int ch;
    do
    {
        printf("\n*****************************************\n");
        printf("*              HASH MENU                *\n");
        printf("*****************************************\n");
        printf("* 1. Print hashed table                *\n");
        printf("* 2. Print table size                  *\n");
        printf("* 3. Print used hash function          *\n");
        printf("* 4. Insert new record                 *\n");
        printf("* 5. Search student                    *\n");
        printf("* 6. Delete record                    *\n");
        printf("* 7. Save hash table to reg.txt        *\n");
        printf("* 0. Back                              *\n");
        printf("*****************************************\n");
        printf("Choose: ");

        char line[32];
        fgets(line, sizeof(line), stdin);
        ch = atoi(line);


        switch (ch)
        {
        case 1:
            printHashTable(*H);
            break;

        case 2:
            printf("Table size: %d\n", (*H)->TableSize);
            break;

        case 3:
            printHashFunctionUsed();
            break;

        case 4:
{
    char name[128], major[128], code[64], title[128], sem[64];
    char temp[32];
    int id, credit;

    printf("Enter student ID: ");
    fgets(temp, sizeof(temp), stdin);
    id = atoi(temp);

    HashEntry E = findHashByID(*H, id);

    if (E != NULL)
    {
        // if found
        printf("Student already exists:\n");
        printf("Name : %s\nID   : %d\nMajor: %s\nCourses:\n",
               E->name, E->id, E->major);
        PrintCourses(E->courses);

        printf("\nEnter new course info:\n");

        printf("Enter course code: ");
        fgets(code, sizeof(code), stdin);
        code[strcspn(code, "\r\n")] = '\0';

        int found = findCourseInfoInHash(*H, code, title, &credit);

        if (found)
        {
            printf("Course found: %s, Credits: %d\n", title, credit);
        }
        else
        {
            printf("Enter new course Details:\n");

            printf("Enter course title: ");
            fgets(title, sizeof(title), stdin);
            title[strcspn(title, "\r\n")] = '\0';

            printf("Enter credit hours: ");
            fgets(temp, sizeof(temp), stdin);
            credit = atoi(temp);
        }

        printf("Enter semester: ");
        fgets(sem, sizeof(sem), stdin);
        sem[strcspn(sem, "\r\n")] = '\0';

        addNewCourse(&E->courses, code, title, credit, sem);
        printf("Course added successfully.\n");
    }
    else
    {
        //if not found(new Student)

        printf("Enter Student Name: ");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\r\n")] = '\0';

        printf("Enter major: ");
        fgets(major, sizeof(major), stdin);
        major[strcspn(major, "\r\n")] = '\0';

        printf("Enter course code: ");
        fgets(code, sizeof(code), stdin);
        code[strcspn(code, "\r\n")] = '\0';


        int found = findCourseInfoInHash(*H, code, title, &credit);

        if (found)
        {
            printf("Course found: %s, Credits: %d\n", title, credit);
        }
        else
        {
            printf("Enter New course Details :\n");

            printf("Enter course title: ");
            fgets(title, sizeof(title), stdin);
            title[strcspn(title, "\r\n")] = '\0';

            printf("Enter credit hours: ");
            fgets(temp, sizeof(temp), stdin);
            credit = atoi(temp);
        }

        printf("Enter semester: ");
        fgets(sem, sizeof(sem), stdin);
        sem[strcspn(sem, "\r\n")] = '\0';

        *H = insertHash(*H, name, id, major, code, title, credit, sem);
        printf("Inserted new record.\n");
    }

    break;
}


        case 5:
        {
            char name[128];

            printf("Enter student name: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\r\n")] = '\0';

            HashEntry E = findHashByNameOrAskID(*H, name);
            if (E==NULL)
                break;

            printf("Found:\n");
            printf("Name : %s\nID   : %d\nMajor: %s\nCourses:\n",
                   E->name, E->id, E->major);
            PrintCourses(E->courses);

            break;
        }



        case 6:
        {
            char name[128];

            printf("Enter student name to delete: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\r\n")] = '\0';

            HashEntry E = findHashByNameOrAskID(*H, name);
            if (E==NULL)
                break;

            if (deleteHashByID(*H, E->id))
                printf("Deleted.\n");
            else
                printf("Not found.\n");

            break;
        }

        case 7:
            saveHashToRegTxt(*H);
            break;
        case 0:
            break;


        default:
            printf("Invalid choice.\n");
        }


    }
    while (ch != 0);
}

int main()
{
    AVLNode tree = NULL;
    HashTable H = NULL;
    int ch;
    do
    {
        printf("\n****************************************\n");
        printf("*            MAIN MENU                 *\n");
        printf("****************************************\n");
        printf("*  1. AVL Operations                   *\n");
        printf("*  2. Hash Table Operations            *\n");
        printf("*  0. Exit                             *\n");
        printf("****************************************\n");
        printf("Choose: ");

        char line[32];
        fgets(line, sizeof(line), stdin);
        ch = atoi(line);

        if (ch == 1) AVLMenu(&tree);
        else if (ch == 2) HashMenu(&H);

    }
    while (ch != 0);

    tree = MakeEmpty(tree);
    freeHashTable(H);
    return 0;
}
