# Streamify
A C++ tool to reformat the unsettling '\n' and to eventually space every n characters. I use it to reformat hex dumps that are interrupted by line feeds or to make hex-streams readable by other tools that only accept spaces as separators. An example usage is giving `streamify` an input file containing some line feed interrupted text and it will output the same text but with spaces instead of line feeds. If you specify `-x 2` it will also space characters in pairs. Hope you like it ;)

## Installation
#### Auto
Download the install.sh and launch it. That's it.

#### Manual
```git clone "https://github.com/SacroBabbuinoDelleNevi/streamify.git"```  
cd into the directory, then:  
```g++ streamify.cpp -o streamify```  
And you're all set up. If you want it to be reachable from every folder you can add it to your path using:  
```export PATH=$PATH:/full/path/to/streamify/```
and add it to your (shell)rc file to make it permanent, or you may want to put the executable in `~/.local/bin` (user only) or `/usr/local/bin` (system-wide) , where also install.sh puts it.
### USAGE:  
	[INPUT] | streamify [OPTIONS]  
	streamify [OPTIONS] < [FILE]  
### OPTIONS:  
	-f --file [FILENAME] (stdout): the file streamify will write to. If it  
	doesn't exist it is created, otherwise is overwritten.    
	-x --hextreme [INT <= 255] (0): specify whether streamify should separate  
	every n characters with a space  
	-d --delimiter [CHAR] (' '): specify the character to insert instead of the line feeds. 
