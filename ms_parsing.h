/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_parsing.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/25 12:59:35 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/26 11:50:07 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MS_PARSING_H
# define MS_PARSING_H

enum	e_type
{
	CMD,
	BUILTIN,
	ARG,
	PIPE,
	RDIN,
	RDOUT,
	APPEND,
	HEREDOC
};

enum	e_quotes
{
	NOQUOTES,
	SQUOTES,
	DQUOTES
};

typedef struct s_data
{
	char			*str;
	char			*cmd_path;
	enum e_type		type;
	enum e_quotes	quotes;
	struct s_data	*next;
	struct s_data	*prev;
}		t_data;

typedef struct s_split_result
{
	char	**parts;
	int		leading_ws;
	int		trailing_ws;
}	t_split_result;

typedef struct s_add_token
{
	int			i;
	char		**env;
	int			command_seen;
	int			expect_redir_target;
	int			hd_del;
	enum e_type	type;
}	t_add_token;

typedef struct s_parse_words
{
	int	split_tail;
	int	saw_quoted;
}	t_parse_words;

typedef struct s_fields_from_plain_words
{
	char	*input;
	int		*i;
	char	**env;
	int		hd_del;
}	t_fields_from_plain_words;

//status_expand
char			*status_expand(char *input, int status);

//input check
int				input_check(char *input);
int				rd_check(char *input);
int				pipe_check(char *input);
int				quote_check(char *input);
void			skip_quotes(char *input, int *i, char q);
int				is_ws(char c);

//expansion
char			*expand(char *var, char **env);
char			*make_fh(int s, char *var);
char			*make_sh(int e, char *var);

//path
char			*search_in_path(char *str, char **env);
char			*search_path_entries(char *path, char *name);
char			*get_path(char **env);
char			*join_path(char *dir, int dir_len, char *name);

//t_data utility functions
void			t_data_add_back(t_data **head, t_data *create);
t_data			*t_data_new(char *str, enum e_quotes quotes,
					enum e_type token_type, char **env);

//tokenizer utils
int				is_operator(char c);
char			**parse_words(char *input, int *i, enum e_quotes *quotes,
					t_add_token add);
int				is_builtin(char *str);
int				is_operator(char c);
int				operator_len(char *input);
enum e_type		operator_type(char *input);
int				count_split_words(char *input);
void			free_split_words(char **words, int count);
char			*parse_quoted_part(char *input, int *i,
					enum e_quotes *quotes, t_add_token add);
t_split_result	*parse_plain_part(char *input, int *i, char **env, int hd_del);
int				add_operator_token(t_data **head, char *input,
					t_add_token *add_token);
int				add_word_tokens(t_data **head, char *input, t_add_token *add);
int				append_to_last(char **fields, int count, char *part);
int				merge_plain_parts(char ***fields, int *count,
					t_split_result *result);
void			remove_split_empty_tail(char **fields, int *count);

#endif
