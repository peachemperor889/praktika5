// OS_lab_1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <windows.h>
#include <stdio.h>
#include <limits>

void listOfDrives();
void driveInfo();
void createDir();
void removeDir();
void createFile();
void copyMoveFile();
void showFileAttributes();
void showFileInfo();
void changeFileAttributes();
void changeFileTime();
void moveFileExFunc();
void printAttributes(DWORD attrs);
int user_input(int max_choice);
bool parseDate(const char* str, SYSTEMTIME& st);
bool parseTime(const char* str, SYSTEMTIME& st);

using namespace std;

int menu() {
    system("cls");
    int choice = -1;
    while (choice < 0 || choice > 11) {
        cout << "What do you want to do?\n";
        cout << "1. Get drives list.\n";
        cout << "2. Get information about drive.\n";
        cout << "3. Create directory.\n";
        cout << "4. Remove directory.\n";
        cout << "5. Create new file.\n";
        cout << "6. Copy and move file.\n";
        cout << "7. MoveFileEx\n";
        cout << "8. Show file info.\n";
        cout << "9. Show file attributes.\n";
        cout << "10. Change file attributes.\n";
        cout << "11. Change file time.\n";
        cout << "0. Exit.\n";
        cout << "Your choice: ";
        choice = user_input(12);
        cout << endl;
    }
    return choice;
}
    
int user_input(int max_choice) {
    int choice;
    char str[50];
    cin >> str;
    while (sscanf_s(str, "%d", &choice) != 1 || choice < 0 || choice > max_choice) {
        cout << "Incorrect input. Try again: ";
        cin >> str;
    }
    return choice;
}

void listOfDrives() {
    DWORD mask = GetLogicalDrives();
    cout << "Logical drives (bit mask): " << mask << "\n";

    char buffer[256];
    DWORD len = GetLogicalDriveStringsA(sizeof(buffer), buffer);
    if (len > 0) {
        cout << "Drives:\n";
        for (char* drive = buffer; *drive; drive += strlen(drive) + 1) {
            cout << "  " << drive << "\n";
        }
    }
    system("pause");
}

void driveInfo() {
    char str[50];
    int choice;
    cout << "Enter disk (e.g. Z:\\): \n";
    cin >> str;

    char diskPath[4];
    strcpy_s(diskPath, str);

    choice = GetDriveTypeA(str);
    switch (choice) {
    case DRIVE_REMOVABLE:
        cout << "It's removable disk\n";
        break;
    case DRIVE_FIXED:
        cout << "It's fixed drive\n";
        break;
    case DRIVE_REMOTE:
        cout << "It's network drive\n";
        break;
    case DRIVE_CDROM:
        cout << "It's compact disk\n";
        break;
    case DRIVE_RAMDISK:
        cout << "It's RAM disk\n";
        break;
    default:
        cout << "Impossible to find disk\n";
        break;
    }

    char volumeName[256] = {0};
    char fileSystemName[256] = {0};
    DWORD serialNumber = 0;
    DWORD maxComponentLength = 0;
    DWORD fileSystemFLags = 0;

    if (GetVolumeInformationA(
        diskPath,
        volumeName,
        sizeof(volumeName),
        &serialNumber,
        &maxComponentLength,
        &fileSystemFLags,
        fileSystemName,
        sizeof(fileSystemName)
    )) {
        cout << "Volume name: " << volumeName << "\n";
        cout << "Serial number: " << serialNumber << "\n";
        cout << "File system: " << fileSystemName << "\n";
        cout << "Max filename length: " << maxComponentLength << "\n";
    }
    else {
        cout << "Failed to get volume information" << "\n";
    }

    ULARGE_INTEGER freeBytesAvailable;
    ULARGE_INTEGER totalNumberOfBytes;
    ULARGE_INTEGER totalFreeBytes;

    if (GetDiskFreeSpaceExA(
        diskPath,
        &freeBytesAvailable,
        &totalNumberOfBytes,
        &totalFreeBytes
    )) {
        double totalGB = (double)totalNumberOfBytes.QuadPart / (1024 * 1024 * 1024);
        double freeGB = (double)totalFreeBytes.QuadPart / (1024 * 1024 * 1024);
        double usedGB = totalGB - freeGB;

        std::cout << "\nDisk space:\n";
        std::cout << "Total: " << totalGB << " GB\n";
        std::cout << "Free: " << freeGB << " GB\n";
        std::cout << "Used: " << usedGB << " GB\n";
    }
        system("pause");
}

void createDir() {
    char str[50];

    cout << "Enter name of new directory: \n";
    cin >> str;

    if (CreateDirectoryA(str, NULL)) {
        cout << "Directory " << str << " created.\n";
    }
    else {
        DWORD error = GetLastError();
        if (error == ERROR_ALREADY_EXISTS) {
            cout << "Directory " << str << " already exists.\n";
        }
        else {
            cout << "Failed to create directory. Error: " << error << "\n";
        }
    }
    system("pause");
}

void removeDir() {
    char str[50];
    int choice;

    cout << "Enter name of directory to delete: \n";
    cin >> str;

    do {
        cout << "You can't undo this. Are you sure you want delete directory?\n";
        cout << "1. Yes.\n";
        cout << "2. No.\n";
        cout << "Your choice: ";
        cin >> choice;

        if (choice == 1) {
            if (RemoveDirectoryA(str)) {
                cout << "Directory " << str << " removed.\n";
            }
            else {
                DWORD error = GetLastError();
                if (error == ERROR_FILE_NOT_FOUND) {
                    cout << "Directory not found.\n";
                }
                else {
                    cout << "Failed to remove directory. Error: " << error << "\n";
                }
            }
            break;
        }
        else if (choice == 2) {
            cout << "Operation cancelled.\n";
            break;
        }
        else {
            cout << "Incorrect input!\n";
        }
    } while (true);
        
        system("pause");
}

void createFile() {
    char file_path[256];
    char file_name[256];
    char full_path[512];

    cout << "Enter path where to create file (e.g. C:\\folder\\): ";
    cin >> file_path;

    cout << "Enter name of new file (e.g. test.txt): ";
    cin >> file_name;

    strcpy_s(full_path, file_path);
    strcat_s(full_path, file_name);

    HANDLE handle = CreateFileA(
        full_path, // file name
        GENERIC_READ | GENERIC_WRITE,  // write and read
        0,  // no razdelenie
        NULL,  // default safety
        CREATE_NEW, // create new 
        FILE_ATTRIBUTE_NORMAL,  // default attribute
        NULL  // no template
    );
    
    if (handle == INVALID_HANDLE_VALUE) {
        DWORD error = GetLastError();

        if (error == ERROR_FILE_NOT_FOUND) {
            cout << "Path not found. File cannot be created.\n";
        }
        else if (error == ERROR_ACCESS_DENIED) {
            cout << "Access denied. Cannot create file.\n";
        }
        else if (error == ERROR_FILE_EXISTS) {
            cout << "Failed to create file. File already exists.\n";
        }
        else {
            cout << "Failed to create file. Error code: " << error << "\n";
        }
    }
    else {
        cout << "File created at: " << full_path << "\n";
        CloseHandle(handle);
    }
    system("pause");
}

void copyMoveFile() {
    char source[MAX_PATH];
    char dest[MAX_PATH];
    int choice;
    do {
        cout << "Choose operation:\n";
        cout << "1. Copy file.\n";
        cout << "2. Move file.\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Enter source file path (e.g. C:\\folder\\file.txt): ";
            cin >> source;

            cout << "Enter destination path (e.g. C:\\newfolder\\file.txt): ";
            cin >> dest;

            DWORD sourceAtt = GetFileAttributesA(source);
            if (sourceAtt == INVALID_FILE_ATTRIBUTES) {
                cout << "Source file not found.\n";
                system("pause");
                return;
            }

            DWORD destAtt = GetFileAttributesA(dest);
            if (destAtt != INVALID_FILE_ATTRIBUTES) {
                cout << "File already exists at destination. No owerwrite allowed.\n";
                system("pause");
                return;
            }

            BOOL result = CopyFileA(source, dest, FALSE);
            if (result) {
                cout << "File copied successfully.\n";
            }
            else {
                DWORD error = GetLastError();
                cout << "Copy failed. Error code: " << error << "\n";
                }
            
            break;
        }
        else if (choice == 2) {
            cout << "Enter source file path (e.g. C:\\folder\\file.txt): ";
            cin >> source;

            cout << "Enter destination path (e.g. C:\\newfolder\\file.txt): ";
            cin >> dest;

            DWORD sourceAtt = GetFileAttributesA(source);
            if (sourceAtt == INVALID_FILE_ATTRIBUTES) {
                cout << "Source file not found.\n";
                system("pause");
                return;
            }

            DWORD destAtt = GetFileAttributesA(dest);
            if (destAtt != INVALID_FILE_ATTRIBUTES) {
                cout << "File already exists at destination. No owerwrite allowed.\n";
                system("pause");
                return;
            }

            BOOL result = MoveFileA(source, dest);
            if (result) {
                cout << "File moved successfully!\n";
            }
            else {
                DWORD error = GetLastError();
                cout << "Move failed. Error code: " << error << "\n";
                }
            
            break;
        }
        else {
            cout << "Incorrect input.\n";
        }
    } while (true);

    system("pause");
}

void moveFileExFunc() {
    char source[MAX_PATH];
    char dest[MAX_PATH];
    int choice;

    cout << "Enter source file path (e.g. C:\\folder\\file.txt): ";
    cin >> source;

    cout << "Enter destination path (e.g. C:\\newfolder\\file.txt): ";
    cin >> dest;

    DWORD sourceAtt = GetFileAttributesA(source);
    if (sourceAtt == INVALID_FILE_ATTRIBUTES) {
        cout << "Source file not found.\n";
        system("pause");
        return;
    }

    DWORD destAtt = GetFileAttributesA(dest);
    bool destExists = (destAtt != INVALID_FILE_ATTRIBUTES && 
        !(destAtt & FILE_ATTRIBUTE_DIRECTORY));

    cout << "File with same name exists at destination.\n";

    cout << "What do you want to do?\n";
    cout << "1. Move without flags.\n";
    cout << "2. Owerwrite.\n";
    cout << "3. Move across volumes (copy + delete source)\n";
    cout << "4. Move across volumes + owerwrite\n";
    cout << "Your choice: ";
    cin >> choice;
    

    DWORD flags = 0;

    switch (choice) {
    case 1:
        flags = 0;
        break;
    case 2:
        flags = MOVEFILE_REPLACE_EXISTING;
        break;
    case 3:
        flags = MOVEFILE_COPY_ALLOWED;
        break;
    case 4:
        flags = MOVEFILE_REPLACE_EXISTING | MOVEFILE_COPY_ALLOWED;
        break;
    }

    BOOL result = MoveFileExA(source, dest, flags);

    if (result)
        cout << "MoveFileEx operation completed successfully.\n";
    else
        cout << "MoveFileEx failed. Error code: " << GetLastError() << "\n";

    system("pause");
}


void showFileAttributes() {
    char file_name[256];
    DWORD attrs;

    do {
        cout << "Enter file path (e.g. C:\\some_dir\\file_name\\): ";
        cin >> file_name;

        attrs = GetFileAttributesA(file_name);
        if (attrs == INVALID_FILE_ATTRIBUTES) {
            cout << "File not found. Try again.\n";
        }
        else {
            break;
        }
    } while (true);
    
    printAttributes(attrs);
    system("pause");
}


void printAttributes(DWORD attrs) {

    cout << "Attribute code: 0x" << hex << attrs << dec << "\n";

    if (attrs & FILE_ATTRIBUTE_ARCHIVE) cout << "- Archive\n";
    if (attrs & FILE_ATTRIBUTE_HIDDEN) cout << "- Hidden\n";
    if (attrs & FILE_ATTRIBUTE_READONLY) cout << "- ReadOnly\n";
    if (attrs & FILE_ATTRIBUTE_SYSTEM) cout << "- System\n";
    if (attrs & FILE_ATTRIBUTE_TEMPORARY) cout << "- Temporary\n";
}


void showFileInfo() {
    char file_name[256];

    do {
        cout << "Enter file path: ";
        cin >> file_name;
    } while 
        (GetFileAttributesA(file_name) == INVALID_FILE_ATTRIBUTES && cout << "File not found. Try again.\n");

    HANDLE hFile = CreateFileA(
        file_name,
        GENERIC_READ,
        FILE_SHARE_READ,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );

    if (hFile == INVALID_HANDLE_VALUE) {
        cout << "Cannot open file\n";
        system("pause");
        return;
    }

    BY_HANDLE_FILE_INFORMATION info;
    if (GetFileInformationByHandle(hFile, &info)) {

        cout << "\nFile size: " << info.nFileSizeLow << " bytes\n";
        cout << "Links: " << info.nNumberOfLinks << "\n";

        FILETIME create, access, write;
        GetFileTime(hFile, &create, &access, &write);

        SYSTEMTIME stUTC, stLocal;
        cout << "\nFile times:\n";
        FileTimeToSystemTime(&create, &stUTC);
        SystemTimeToTzSpecificLocalTime(NULL, &stUTC, &stLocal);
        

        printf("Created: %02d.%02d.%04d %02d:%02d:%02d\n",
            stLocal.wDay, stLocal.wMonth, stLocal.wYear,
            stLocal.wHour, stLocal.wMinute, stLocal.wSecond);

        FileTimeToSystemTime(&access, &stUTC);
        SystemTimeToTzSpecificLocalTime(NULL, &stUTC, &stLocal);
        

        printf("Accessed: %02d.%02d.%04d %02d:%02d:%02d\n",
            stLocal.wDay, stLocal.wMonth, stLocal.wYear,
            stLocal.wHour, stLocal.wMinute, stLocal.wSecond);

        FileTimeToSystemTime(&write, &stUTC);
        SystemTimeToTzSpecificLocalTime(NULL, &stUTC, &stLocal);
       

        printf("Modified: %02d.%02d.%04d %02d:%02d:%02d\n",
            stLocal.wDay, stLocal.wMonth, stLocal.wYear,
            stLocal.wHour, stLocal.wMinute, stLocal.wSecond);
    }

    CloseHandle(hFile);

    system("pause");
}


void changeFileAttributes() {
    char file_name[256];
    int choice;
    
    do {
        cout << "Enter file path: ";
        cin >> file_name;
    } while 
        (GetFileAttributesA(file_name) == INVALID_FILE_ATTRIBUTES && 
            cout << "File not found. Try again.\n");

    DWORD attrs = GetFileAttributesA(file_name);
    DWORD newAttrs = attrs;

    cout << "Choose attribute:\n";
    cout << "1. ReadOnly\n";
    cout << "2. Hidden\n";
    cout << "3. Archive\n";
    cout << "4. System\n";
    cout << "Choice: ";

    choice = user_input(4);

    switch (choice) {
    case 1: newAttrs ^= FILE_ATTRIBUTE_READONLY; break;
    case 2: newAttrs ^= FILE_ATTRIBUTE_HIDDEN; break;
    case 3: newAttrs ^= FILE_ATTRIBUTE_ARCHIVE; break;
    case 4: newAttrs ^= FILE_ATTRIBUTE_SYSTEM; break;
    }

    if (SetFileAttributesA(file_name, newAttrs))
        cout << "Attribute changed\n";
    else
        cout << "Error: " << GetLastError() << "\n";

    system("pause");
}


bool parseDate(const char* str, SYSTEMTIME& st) {
    int d, m, y;

    if (sscanf_s(str, "%d.%d.%d", &d, &m, &y) != 3)
        return false;

    if (d < 1 || d > 31) return false;
    if (m < 1 || m > 12) return false;

    st.wDay = d;
    st.wMonth = m;
    st.wYear = y;

    return true;
}


bool parseTime(const char* str, SYSTEMTIME& st) {
    int h, min, s;

    if (sscanf_s(str, "%d:%d:%d", &h, &min, &s) != 3)
        return false;

    if (h < 0 || h > 23) return false;
    if (min < 0 || min > 59) return false;
    if (s < 0 || s > 59) return false;

    st.wHour = h;
    st.wMinute = min;
    st.wSecond = s;

    return true;
}


void changeFileTime() {
    char file_name[256];
    int choice;
    int dateDay, dateMonth, dateYear;
    int timeHour, timeMin, timeSec;

    // Ввод пути к файлу
    do {
        cout << "Enter file path: ";
        cin >> file_name;
        if (GetFileAttributesA(file_name) == INVALID_FILE_ATTRIBUTES)
            cout << "File not found. Try again.\n";
        else
            break;
    } while (true);

    HANDLE hFile = CreateFileA(
        file_name,
        GENERIC_WRITE,
        FILE_SHARE_READ,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );

    if (hFile == INVALID_HANDLE_VALUE) {
        cout << "Cannot open file\n";
        system("pause");
        return;
    }

    FILETIME createTime, accessTime, writeTime;
    GetFileTime(hFile, &createTime, &accessTime, &writeTime);

    SYSTEMTIME st;
    FileTimeToSystemTime(&writeTime, &st); // текущее время для инициализации

    cout << "\nChoose attribute to change:\n";
    cout << "1. Creation time\n";
    cout << "2. Last access time\n";
    cout << "3. Last write time\n";
    cout << "Choice: ";
    cin >> choice;

    FILETIME* targetTime;

    if (choice == 1)
        targetTime = &createTime;
    else if (choice == 2)
        targetTime = &accessTime;
    else
        targetTime = &writeTime;

    SYSTEMTIME stUTC, stLocal;

    FileTimeToSystemTime(targetTime, &stUTC);
    SystemTimeToTzSpecificLocalTime(NULL, &stUTC, &stLocal);

    cout << "Enter date (DD.MM.YYYY) or 0 to skip: ";
    if (scanf_s("%d.%d.%d", &dateDay, &dateMonth, &dateYear) == 3 && dateDay != 0) {
        stLocal.wDay = dateDay;
        stLocal.wMonth = dateMonth;
        stLocal.wYear = dateYear;
    }
    else {
        cout << "Date change skipped.\n";
        char ch; while ((ch = getchar()) != '\n' && ch != EOF);
    }

    cout << "Enter time (HH:MM:SS) or 0 to skip: ";
    if (scanf_s("%d:%d:%d", &timeHour, &timeMin, &timeSec) == 3 && timeHour != 0) {
        stLocal.wHour = timeHour;
        stLocal.wMinute = timeMin;
        stLocal.wSecond = timeSec;
    }
    else {
        cout << "Time change skipped.\n";
        char ch; while ((ch = getchar()) != '\n' && ch != EOF);
    }

    if (!TzSpecificLocalTimeToSystemTime(NULL, &stLocal, &stUTC)) {
        cout << "Error converting local time to UTC. Code: " << GetLastError() << "\n";
        CloseHandle(hFile);
        system("pause");
        return;
    }

    FILETIME ft;

    if (!SystemTimeToFileTime(&stUTC, &ft)) {
        cout << "Error converting SYSTEMTIME to FILETIME. Code: " << GetLastError() << "\n";
        CloseHandle(hFile);
        system("pause");
        return;
    }

    if (choice == 1)
        createTime = ft;
    else if (choice == 2)
        accessTime = ft;
    else
        writeTime = ft;

    if (SetFileTime(hFile, &createTime, &accessTime, &writeTime))
        cout << "Time updated successfully\n";
    else
        cout << "Error: " << GetLastError() << "\n";

    CloseHandle(hFile);

    system("pause");
}


int main()
{
    int choice;
    do {
        choice = menu();
        switch (choice) {
        case 0:
            cout << "Exit programm." << endl;
            break;
        case 1:
            listOfDrives();
            break;
        case 2:
            driveInfo();
            break;
        case 3:
            createDir();
            break;
        case 4:
            removeDir();
            break;
        case 5:
            createFile();
            break;
        case 6:
            copyMoveFile();
            break;
        case 7:
            moveFileExFunc();
            break;
        case 8:
            showFileInfo();
            break;
        case 9:
            showFileAttributes();
            break;
        case 10:
            changeFileAttributes();
            break;
        case 11:
            changeFileTime();
            break;
        }
    } while (choice != 0);
    return 0;
}