# StudyBuddy

Our Youtube video: https://youtu.be/XkHlMhU6l8M

A comprehensive task and course management application designed to help students organize their academic life. Built with C++ and Qt6.

![Qt](https://img.shields.io/badge/Qt-6.10.1-green?logo=qt)
![C++](https://img.shields.io/badge/C++-17-blue?logo=cplusplus)
![License](https://img.shields.io/badge/License-MIT-yellow)

## Features

### Task Management
- Create, edit, and delete tasks with priorities (1-10)
- Set due dates and estimated completion times
- Categorize tasks (Homework, Assignment, Reading, Lab, Other)
- Add subtasks for complex assignments
- Mark tasks as "Daily" for your daily planner
- Sort and group tasks by various criteria

### Course Management
- Add courses with lecture times, instructor, and term info
- Color-code courses for easy identification on calendar
- Archive/restore courses when semesters end
- View all tasks associated with each course
- Multiple lecture time slots per course

### Calendar View
- Monthly and weekly calendar views
- View tasks and lectures on their scheduled dates
- Filter by specific courses
- Hide/show lecture times
- Click any day to see detailed events

### Dashboard
- Quick overview of upcoming tasks
- Active courses summary
- Quick access widgets
- Task completion statistics

### Smart Notifications
- Customizable reminder times
- Start-time notifications based on estimated duration
- Popup notifications for upcoming deadlines

### Account Management
- Secure user accounts with password hashing
- Per-user data isolation
- Customizable notification preferences

## Architecture & Design Patterns

StudyBuddy implements several OOP design patterns:

| Pattern | Implementation | Purpose |
|---------|---------------|---------|
| **Singleton** | `DataManager` | Single point for all data persistence |
| **Facade** | `InterfaceManager` | Unified interface for UI components |
| **Observer** | `TaskManager` + `TaskObserver` | Notify on task creation/completion |
| **Builder** | `TaskBuilder` | Fluent construction of Task objects |

### Project Structure

```
StudyBuddy/
├── core/           # Business logic and domain models
│   ├── Task.cpp/h
│   ├── Course.cpp/h
│   ├── User.cpp/h
│   ├── TaskManager.cpp/h
│   ├── CourseManager.cpp/h
│   ├── AccountManager.cpp/h
│   ├── TaskBuilder.cpp/h
│   └── ...
├── data/           # Data persistence layer
│   ├── DataManager.cpp/h
│   └── ICourseDataManager.h
├── ui/             # User interface components
│   ├── InterfaceManager.cpp/h
│   ├── DashboardPage.cpp/h
│   ├── CalendarPage.cpp/h
│   ├── TaskPage.cpp/h
│   ├── CoursesPage.cpp/h
│   └── ...
├── resources/      # Images and icons
├── tests/          # Google Test unit tests
├── docs/           # UML diagrams
└── bin/            # Compiled executable
```

## 🔧 Prerequisites

- **Qt 6.x** (tested with Qt 6.10.1)
- **MinGW 13.x** or compatible C++17 compiler
- **Qt Creator** (recommended) or command-line tools

### Installing Qt

1. Download Qt Online Installer from [qt.io](https://www.qt.io/download-qt-installer)
2. Run the installer and sign in (free account required)
3. Select:
   - Qt 6.10.x (or latest 6.x)
   - MinGW 13.x 64-bit compiler
   - Qt Creator IDE

## Building the Application

### Option 1: Using Qt Creator (Recommended)

1. Open Qt Creator
2. File → Open File or Project
3. Select `StudyBuddy.pro`
4. Configure the project with your Qt kit (e.g., "Desktop Qt 6.10.1 MinGW 64-bit")
5. Click the **Build** button (hammer icon) or press `Ctrl+B`
6. Click **Run** (green play button) or press `Ctrl+R`

The executable will be created in `bin/StudyBuddy.exe`

### Option 2: Command Line (Windows)

1. Open **Qt Command Prompt** (from Start Menu → Qt)

2. Navigate to project directory:
   ```cmd
   cd C:\path\to\oop-assignment-2-tina-janice-and-kyle
   ```

3. Create build directory and build:
   ```cmd
   mkdir build
   cd build
   qmake ..\StudyBuddy.pro CONFIG+=release
   mingw32-make
   ```

4. The executable will be at `bin/StudyBuddy.exe`

### Option 3: Using PowerShell

```powershell
# Set Qt paths (adjust version numbers if needed)
$env:Path = "C:\Qt\Tools\mingw1310_64\bin;C:\Qt\6.10.1\mingw_64\bin;" + $env:Path

# Navigate to project
cd "C:\path\to\oop-assignment-2-tina-janice-and-kyle"

# Build
mkdir build -Force
cd build
qmake ..\StudyBuddy.pro CONFIG+=release
mingw32-make
```

## Deploying the Application

To create a standalone executable that can run on other Windows computers:

1. Build in **Release** mode (not Debug)

2. Run `windeployqt` to copy required Qt DLLs:
   ```cmd
   cd bin
   windeployqt StudyBuddy.exe
   ```

3. The `bin` folder now contains everything needed to run the app

4. Zip the entire `bin` folder and share it!

### Manual Deployment

If `windeployqt` isn't available, copy these files to the same folder as `StudyBuddy.exe`:

From `C:\Qt\6.10.1\mingw_64\bin\`:
- `Qt6Core.dll`
- `Qt6Gui.dll`
- `Qt6Widgets.dll`

From `C:\Qt\6.10.1\mingw_64\plugins\`:
- `platforms\qwindows.dll` (put in `platforms` subfolder)
- `styles\qwindowsvistastyle.dll` (put in `styles` subfolder)

From `C:\Qt\Tools\mingw1310_64\bin\`:
- `libgcc_s_seh-1.dll`
- `libstdc++-6.dll`
- `libwinpthread-1.dll`

## Running Tests

The project includes Google Test unit tests:

```cmd
cd tests
qmake tests.pro
mingw32-make
release\StudyBuddyTests.exe
```

Tests cover:
- `TaskManager` - Task creation, deletion, observer notifications
- `CourseManager` - Course CRUD operations with mock data manager

## 👥 Authors

- **Tina**
- **Janice**
- **Kyle**

## License

This project was created for CS3307 - Object-Oriented Design at Western University.

---

## 🐛 Troubleshooting

### "Qt platform plugin could not be initialized"
Make sure the `platforms` folder with `qwindows.dll` is next to the executable.

### "Missing DLL" errors
Run `windeployqt` or manually copy the required DLLs (see Deployment section).

### Build fails with "qmake not recognized"
Make sure Qt's bin directory is in your PATH, or use the full path:
```cmd
C:\Qt\6.10.1\mingw_64\bin\qmake.exe
```

### Tests fail to compile
Ensure Google Test is in the `googletest-main` folder and the include paths in `tests.pro` are correct.
