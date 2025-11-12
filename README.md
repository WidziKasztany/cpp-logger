# CPP-Logger

It's the logging library I quickly wrote while doing my other project that I decided to just separately upload here.

![](screenshot.bmp)

It's **NOT** cross platform, although it shouldn't be too hard to port it, as the only 2 functions that use Windows API are for retrieving console window size (width) and changing console color. It was also specifically developed for MSVC and hasn't been tested on other compilers, which means that there might be errors while using it in your project.

```c++
Logger::get().log("Engine", LogLevel::_SEVERE, "Shaders couldn't be Loaded/Compiled! Closing app...");

Logger::get().stream("Engine") << "Closing all background tasks!" << Logger::end();
Logger::get().stream("Stats") << "Anonymous Stats Collecting BG Task #1 Something was Closed!" << Logger::end();
Logger::get().stream("API") << "Sending crash raport... (Version 1.7.1 build a26b4c82) [16GB RAM, RTX 3060 Windows 10]" << Logger::end();
Logger::get().stream("API") << "Sent crash raport! Fetching data about newest version..." << Logger::end();
Logger::get().stream("API") << "Newest version is Version 1.7.1 build a26b4c82! You're up to date!" << Logger::end();
Logger::get().stream("Windows") << LogLevel::_WARN << "Detected an app that tried to disable uBlock Origin!" << Logger::end();

Logger console;
console.log("Hello World!");

console.registerCallback([&](LogMessageEvent& event){
    std::cout << event.message << std::endl;
    
    std::fstream fs("logs.txt", std::ios::out | std::ios::app);
    fs << event.message << std::endl;
})
```