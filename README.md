*This project has been created as part of the 42 curriculum by flaltens , asadik.*

#DESCRIPTION:

The Minishell Project aims to recreate some of the functionalities of Bash, including Commands, Builtins and Signals. It does so by reading the Users Command Lines and Parsing them into Tokens to give to the Execution Part.


CMD & BUILTINS:

The Builtins included in this Project are echo, cd, pwd, export, unset, env and exit.
Every shell command works both with relative and absolute Paths.


SIGNALS:

ctrl-C displays a new prompt on a new Line or cancels a current Process.
ctrl-D exits the Shell or cancells a current Process.
ctrl-\ does nothing


#COMMAND LIFECYCLE:

Lets take a simple Cmd like "ls -l". First the Line is checked for Syntax Errors. In this case there are none so the input-line is passed to the Tokenizer which splits the input into word-tokens based on what type of Word it is. In this example "ls" is given the type "CMD" and "-l" the type "ARG". This List is first passed to the Heredoc handler which checks for any "<<" in the List. Since there are none here the Handler simply returns an empty Heredoc-List. Next we check for any Pipes (in which case we would need to create Pipes and dup them), but there are none so the List is passed again to the single Command Handler. After checking for Redirects (in which case we would need dup2 the file-descriptors), it's a simple check whether the first Tokens Type is that of "BUILTIN" or "CMD". In our example "ls" is a "CMD" and hence gets passed to "single_run_c", where we create a Childprocess in order to pass the Command to execve. Meanwhile the Parentprocess waits for the Child to finish and cleans up, giving a new prompt.


#INSTRUCTIONS:

running the Minishell is accomplished by calling "make" in the Root Reporsitory and running "./minishell" without Arguments. From there you may use it similiarly to Bash.


USAGE EXAMPLES:

after opening minishell you can try running:
"env | grep HOME"
"cd .."
"cat << eof"
.
.
.


#RESOURCES:

stackoverflow.com
youtube.com
the C man Pages

no AI was used in the making of this Project.
