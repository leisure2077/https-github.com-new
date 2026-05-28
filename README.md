# Qt5 Random Joke Generator

A simple Qt5 desktop application that fetches and displays random jokes using the [JokeAPI](https://api-ninjas.com/api/jokes).

## Features

- Clean and intuitive GUI
- Fetches jokes from an external API
- Error handling for network issues
- Responsive user interface with status updates

## Requirements

- Qt5 (Core, Gui, Widgets, Network modules)
- CMake 3.16 or higher
- C++17 compatible compiler

## Building

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Running

```bash
./JokeGenerator
```

Click the **"Generate Joke"** button to fetch and display a random joke.

## API Used

- **JokeAPI**: https://api-ninjas.com/api/jokes
- Free API, no authentication required

## Project Structure

```
qt5-joke-generator/
├── CMakeLists.txt
├── README.md
└── src/
    ├── main.cpp
    ├── mainwindow.h
    ├── mainwindow.cpp
    ├── jokefetcher.h
    └── jokefetcher.cpp
```

## How It Works

1. **JokeFetcher**: Handles API communication using Qt's `QNetworkAccessManager`
2. **MainWindow**: Provides the GUI with a button to generate jokes and a display area
3. **Signal/Slot**: Uses Qt's signal/slot mechanism for asynchronous API calls
