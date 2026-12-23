#include <iostream>
#include <iomanip>
#include <thread>
#include "photoReset.h"

using namespace std::string_view_literals;

//Notes:
//In the future, move toml to Appdata or ~/.config for better user experience and to avoid issues with permissions in CWD.

/* int main(int __argc, char** __argv) {

    photo::photoSettings newSort;

    toml::table settingsTable = toml::parse_file("settings.toml");

    static constexpr std::string_view cameraTest = R"(      
        CameraBrand = 'Fujifilm'
        CameraModel = 'X-T30 III'
        Formats = [ '.RAF', '.JPEG' ]
    )"sv; //keep for insert_or_assign tests
    
    toml::table newTable = toml::parse(cameraTest);
    std::string key, value;

    key = cameraTest.substr(0, cameraTest.find('=') - 1);
    value = cameraTest.substr(cameraTest.find('=') + 2, cameraTest.find('\n') - cameraTest.find('=') - 3);
 
    //----------------------------------------------------------------------------//

    photo::photoSort newSort2;

    std::filesystem::path testUnit = newSort2.setCWD("C:\\Users\\marbl\\Desktop\\photorina test\\test1");
    std::filesystem::path unitDestination = newSort2.setDestination("C:\\Users\\marbl\\Desktop\\photorina test\\test2");
       

    //newSort2.moveToDestination("C:\\Users\\marbl\\Desktop\\photorina test\\test1", "C:\\Users\\marbl\\Desktop\\photorina test\\test2");

    newSort2.autoMove();
    return 0;
} 
make run ARGS=    
*/
struct inputStorage {
    std::vector<int> additionals;
    std::vector<std::string> parsedArgv;
};


void help(const char* programName) {
    std::cout << "Photorina - Photo Sorting and Organization Utility\n\n";
    std::cout << "Usage: " << programName << " [OPTIONS]\n\n";

    std::cout << "On first run, the program automatically detects and sets the \n";
    std::cout << "main designated photos folder as the 'destination directory.'\n";

    std::cout << "Set your designated destination folder by using '-sd' followed by the path in the command line\n";
    std::cout << "(Right click on a folder on your File Explorer and click 'Copy as Path' to get the full path name)\n";

    std::cout << "Options:\n";
    std::cout << "  -h, --help              Display this help message\n";
    std::cout << "  -c                      Activate 'Add Camera' utility command\n";
    std::cout << "  -lc                     Lists cameras that are added\n";
    std::cout << "  -dc '<camera name>'     Delete camera listed in settings\n";
    std::cout << "  -sd <path>              Set destination directory for photo sorting\n";
    std::cout << "  -sc <path>              Set source directory that contains current photos\n";
    std::cout << "  -b <source> <dest>      Move all files from source to destination\n";
    std::cout << "  -a                      Automatically move files from your settings\n";
    std::cout << "  -md <id> <value>        Change metadata properties on settings\n";
    std::cout << "  -setting                Print out the current settings\n";  //NOTE: implement last
}

//command line interface parsing basic algorithm
//Receive commands stored in argv array, and process them
//Store string to int into struct array and process on main function (make appropriate command calls)
int CLI_Parse(int argc, char** argv, inputStorage& storage) {
    //debug
    //std::cout << argc << std::endl;
    //if no argument, display a usage line, error line and "Type photorina -h to see a list of options"
    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " [OPTION] <path>" << std::endl;
        std::cerr << argv[0] << ": error: you must provide a command and path to your folder" << std::endl;
        std::cout << "Type " << argv[0] << " -h or " << argv[0] << " --help to see a list of options and the usage guide" << std::endl;
        std::cout << "Note: first time run initiates a configuration set up. Please make sure to follow the instructions when prompted" << std::endl;
        return -1;
    }

    if (argv[1] == std::string("-h") || argv[1] == std::string("--help")) {
        help(argv[0]);
        return 0;
    }

    if (argv[1] == std::string("-c")) {
        storage.parsedArgv.push_back(argv[1]);
        return 1;
    }

    if (argv[1] == std::string("-lc")) {
        storage.parsedArgv.push_back(argv[1]);
        return 2;
    }

    if (argv[1] == std::string("-dc")) {
        storage.parsedArgv.push_back(argv[1]);
        //TODO: combine camera details with argv[2] and after to form the full camera name in one string
        if (argc < 3) {
            //TODO: figure logic for multiple camera inputs, also for delimiters i.e inputs with "quotation marks"
            //Require commas to split between multiple camera names
            std::cerr << "Error: You must provide the camera name(s) after the -dc option." << std::endl;
            return -1;
        }
        //Steps
        storage.parsedArgv.push_back(argv[2]); //assume ' ' is used in input for camera name
        return 3;
    }

    if (argv[1] == std::string("-sd")) {
        storage.parsedArgv.push_back(argv[1]);

        if (argc < 3) {
            std::cerr << "Error: You must provide the subdirectory path after the -sd option." << std::endl;
            return -1;
        }

        storage.parsedArgv.push_back(argv[2]);
        return 4;
    }

    if (argv[1] == std::string("-sc")) {
        storage.parsedArgv.push_back(argv[1]);

        if (argc < 3) {
            std::cerr << "Error: You must provide the subdirectory path after the -sc option." << std::endl;
            return -1;
        }

        storage.parsedArgv.push_back(argv[2]);
        return 5;
    }

    if (argv[1] == std::string("-b")) {
        storage.parsedArgv.push_back(argv[1]);

        if (argc < 4) {
            std::cerr << "Error: one or more values are missing:" << std::endl;
            //determine which path input is missing below
            if (argc < 3) {
                std::cerr << "Path 1 (Source path) is missing." << std::endl; 
                std::cerr << "Path 2 (Destination path) is missing." << std::endl;
            }
            else {
                std::cerr << "Path 2 (Destination path) is missing." << std::endl;
            }
            return -1;
        }

        storage.parsedArgv.push_back(argv[2]);
        storage.parsedArgv.push_back(argv[3]);
        return 6;
    }

    if (argv[1] == std::string ("-debug")) {
        storage.parsedArgv.push_back(argv[1]);
        return 100;
    }



    throw std::runtime_error("Unknown command. Use -h or --help for a list of options.");
}


int main(int argc, char** argv) {
    inputStorage storage;
    bool settingFileValid = false;
    int parseReturn = CLI_Parse(argc, argv, storage);
    std::cout << "CLI_Parse returned: " << parseReturn << std::endl;

    std::filesystem::path test = std::filesystem::current_path();

    for (std::filesystem::directory_iterator it(test); it != std::filesystem::directory_iterator(); ++it) {
        if (std::filesystem::exists(test / "settings.toml")) {
            settingFileValid = true;

//            std::cout << "DEBUG: settingFileValid = " << settingFileValid << std::endl;
            break;
        }
    }

    if (!settingFileValid) {
        std::cout << "Warning - Settings file not found." << std::endl;
        std::cout << "Warning - First time configuration starting..." << std::endl;
        std::cout << "Warning - PLease follow the incoming prompts as they appear." << std::endl;
        photo::photoSettings initPhotos;
        
        for (std::filesystem::directory_iterator it(test); it != std::filesystem::directory_iterator(); ++it) {
            if (!std::filesystem::exists(test / "settings.toml")) {
                throw std::runtime_error("Error: Failed to create settings.toml. Please check your file permissions and try again.");
            }

            settingFileValid = true;
            std::cout << "'settings.toml' created in APPDATA/locallow/photorina" << std::endl;
            break;
        }

        std::cout << "Configuration complete. Please run the program again: " << argv[0] << " -h for more options." << std::endl;
        return 0;
    }

    if (settingFileValid && parseReturn >= 0) {
        std::cout << "Input stored: " << storage.parsedArgv[0] << std::endl; 
        photo::photoSettings initPhotos;
        photo::photoSort sortFile;

        switch (parseReturn) {
            
            case -1:
                throw std::runtime_error("No given option. Stop");
            case 0:
                return 0;

            case 1: {
                std::vector<std::string> cameraList = initPhotos.addCamera();
                initPhotos.addCamera(cameraList);
                break;
            }

            case 2: {
                initPhotos.listCamera();
                break;
            }
            
            case 3: {
                //std::cout << storage.parsedArgv[1] << std::endl;

                //TODO: fix bad_alloc error stemming from argv[2]
                //"test" string is ok, does not trigger bad_alloc
                //"test spaced" string is ok. bug might be caused by how argv[2] is being parsed or passed.
                //a direct call to argv[2] over the storage.parsedArgv struct does not trigger the bad_alloc error.
                //FIXED: parsedArgv should not go over index 1 else it calls the vector beyond its size and triggers bad_alloc


                initPhotos.deleteCamera(storage.parsedArgv[1]);


                break;
            }

            case 4: {
                std::filesystem::path newPath = storage.parsedArgv[1];

                if (!std::filesystem::exists(newPath)) {
                    throw std::runtime_error("The specified path does not exist.");
                }

                std::cout << "The specified path exists: " << newPath << std::endl;

                sortFile.setCWD(storage.parsedArgv[1]);

                break;
            }

            case 5: {
                std::filesystem::path newPath = storage.parsedArgv[1];    
                if (!std::filesystem::exists(newPath)) {
                    throw std::runtime_error("The specified path(s) does not exist.");
                }

                sortFile.setDestination(storage.parsedArgv[1]);

                break;
            }

            case 6: {
                std::filesystem::path pathA = storage.parsedArgv[1];    //source path
                std::filesystem::path pathB = storage.parsedArgv[2];    //dest path
                if (!std::filesystem::exists(pathA) || !std::filesystem::exists(pathB)) {
                    throw std::runtime_error("The specified path(s) does not exist.");
                }

                sortFile.moveToDestination(storage.parsedArgv[1], storage.parsedArgv[2]);
 
                break;
            }

            case 100: { //debug use only, meant for testing variables/functionality. delete after completion.
                static constexpr std::string_view tomlFile = R"(
                    [[Camera]]
                    CameraBrand = "Fujifilm"
                    CameraModel = "X-Pro 5"
                    Formats = ["RAW", "JPEG"]

                    [[Camera]]
                    CameraBrand = "Canon"
                    CameraModel = "EOS R5"
                    Formats = ["RAW", "JPEG"]
                )"sv;

                toml::table testTable = toml::parse(tomlFile);
                //std::cout << "Before modification: " << testTable << std::endl;

                if (toml::array* cameraArray = testTable["Camera"].as_array()) {
                    constexpr std::string_view cameraBrand = "Fujifilm";
                    constexpr std::string_view cameraModel = "X-Pro 5";

                    for (auto it = cameraArray->begin(); it != cameraArray->end();) {
                        const toml::table* camera = it->as_table();
                        if (camera &&
                            (*camera)["CameraBrand"].value<std::string_view>() == cameraBrand &&
                            (*camera)["CameraModel"].value<std::string_view>() == cameraModel) {
                            it = cameraArray->erase(it);
                        } else {
                            ++it;
                        }
                    }
                    
                    
                    //std::cout << "After modification: " << testTable << std::endl;
                    
                }

                    
                break;
            }
        }
    }

    
    return 0;
}


