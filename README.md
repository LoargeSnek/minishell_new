*This project has been created as part of the 42 curriculum by flaltens , asadik.*

# DESCRIPTION:

The Minishell Project aims to recreate some of the functionalities of Bash, including commands, builtins and signals. It does so by reading the Users Command Lines and Parsing them into Tokens to give to the Execution Part.


### CMD & BUILTINS:

The Builtins included in this Project are echo, cd, pwd, export, unset, env and exit.
Every shell command works both with relative and absolute Paths.


### SIGNALS:

- ctrl-C displays a new prompt on a new Line or cancels a current Process.
- ctrl-D exits the Shell or cancells a current Process.
- ctrl-\ does nothing in interactive Mode and quits ongoing Prozesses.


### GLOBAL VARIABLE:

One Global Variable is used in order to properly handle Signals.


### REDIRECTS:

The following Redirects are supported:
- "<<" opens a temporary file which can be written to and needs to be given a delimiter to know when to stop.
- "<" redirects input from std to the given file.
- ">" redirects output from std to the given file.
- ">>" redirects ouput from std to the given file in append mode.


### HISTORY:

By pressing the up- and down- Arrowkeys the User can cycle through the History of written commands. The History does NOT include Commands written outside the current Shell.


### UNCLOSED QUOTES & SPECIAL CHARACTERS:

In the case of unclosed Quotes, Minishell simply gives back an Error Message. In the Case of special Characters such as ";" these are simply handled as part of an Argument instead of their functionality in Bash.

### EXPANSION:

if an Argument is preceded by the "$", the Argument is replaced in processing by its Value in the Environement (e.g. "$PWD" is replaced bye its actual Value). Note that this does NOT happen if the Argument is in single-quotes.\
Additionally "$?" expands to the Status of the most recently executed cmd.


### PIPES:

the "|" Character signals to the Shell that it needs to create Pipes and split up the Command, connecting each cmds output to the Input of the next cmd in the Pipeline. The Final cmd in the Pipeline simply connects to std-output.


### BUILTINS:

#### ECHO:

echo writes the the given Argument into std-output followed by a newline. If given the option -n the newline is not printed.

example: "echo Hello"

#### CD:

cd switches the current directory to the one given as an argument. "." stays in the current directory, ".." leaves the current directory, "-" switches to the old directory (as defined in the Environement by the "OLDPWD" Variable) and no argument switches to the HOME directory.

example: "cd libft"

#### PWD:

pwd takes no Arguments and display the current Directory.

example: "pwd"


#### EXPORT:

export saves the given Argument as a Variable in the environement and needs the Format of *VariableName*=*VariableValue*. Given no Arguments export displays the Environement in Alphabetically sorted order. Exporting invalidly does not add an entry to the export list.

example: "export TEST=Hello"


#### UNSET:

unset deletes the given Variable from the Environement.

example: "unset PATH"


#### ENV:

env displayes the Environement in not sorted Order.

example: "env"


#### EXIT:

exit exits the current Minishell with the Argument being the Exitcode, which can be checked by "$?". Given no Argument the Exitcode becomes the Status of the most recently executed cmd.

example: "exit 1"


### COMMAND LIFECYCLE:

Lets take a simple Cmd like "ls -l". First the Line is checked for Syntax Errors. In this case there are none so the input-line is passed to the Tokenizer which splits the input into word-tokens based on what type of Word it is. In this example "ls" is given the type "CMD" and "-l" the type "ARG". This List is first passed to the Heredoc handler which checks for any "<<" in the List. Since there are none here the Handler simply returns an empty Heredoc-List. Next we check for any Pipes (in which case we would need to create Pipes and dup them), but there are none so the List is passed again to the single Command Handler. After checking for Redirects (in which case we would need dup2 the file-descriptors), it's a simple check whether the first Tokens Type is that of "BUILTIN" or "CMD". In our example "ls" is a "CMD" and hence gets passed to "single_run_c", where we create a Childprocess in order to pass the Command to execve. Meanwhile the Parentprocess waits for the Child to finish and cleans up, giving a new prompt.


### INSTRUCTIONS:

running the Minishell is accomplished by calling "make" in the Root Reporsitory and running "./minishell" without Arguments. From there you may use it similiarly to Bash.


### USAGE EXAMPLES:

after opening minishell you can try running:\
"env | grep HOME"\
"cd .."\
"cat << eof"\
.\
.\
.


### IMPORTANT NOTES:

The Readline Function, which is used both for standard input as well as Heredoc inherently causes Memory Leaks, (same with the add_history function). In order to check for Leaks properly you may need a Suppression File.


### RESOURCES:

stackoverflow.com\
youtube.com\
geeksforgeeks.org\
the C man Pages

no AI was used in the making of this Project.
