/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/27 23:36:06 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/06 20:12:21 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "libft/libft.h"
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <readline/history.h>
# include <readline/readline.h>

# define HISTORY_FILE ".custom_history"

typedef enum e_mode
{
	LINE_FREE,
	PROGRAM_FREE,
}					t_mode;

typedef enum e_status
{
	NO_QUOTE,
	O_QUOTE,
	D_QUOTE,
}					t_status;

typedef enum e_token //e_token_type
{
	WORD,
	SPACE_WORD,
	CMD,
	O_LESS,
	D_LESS,
	PIPE,
	O_GREATER,
	D_GREATER,
	CREAT_FILE,
	CREAT_APPEND_FILE,
	EXISTS_FILE,
	HEREDOC,
	BUILTIN,
}					t_token_type;

typedef struct s_line
{
	char			*line;
	struct s_line	*next;
}					t_line;

typedef struct s_env
{
	char			*name;
	char			*value;
	struct s_env	*next;
}					t_env;

typedef struct s_cmd
{
	struct s_token	*token;			//! ilgili tokenın (sadece cmdlerin) bilgisini tutacak node.
	char			**str;			//! *** yerine cmdlerin noodlarında tutmak daha mantıklı...
	char			*path;		//! çalışacak komutun pathi
	struct s_cmd	*next;		//* cmdlerin arasında gezmemi sağlayacak node.
	struct s_cmd	*prev;
	
}					t_cmd;

typedef struct s_pipe
{
	struct s_token	*token;			//! ilgili tokenın (sadece pipeların) bilgisini tutacak node.

	struct s_pipe	*next;		//* pipeler arasında gezmemi sağlayacak node.
	struct s_pipe	*prev;
}					t_pipe;


typedef struct s_token			//token_type
{
	char			*str;
	t_token_type	type;
	t_status		status;
	int				fd[2];
	struct s_token	*next;
	struct s_token	*prev; //! kaldırılabilir


	//* iki tane struct oluştur... 
	
	//!	struct s_cmd	*cmd_next;
	//!	struct s_cmd	*cmd_prev;
	
	//!	struct s_cmd	*pipe_next;
	//!	struct s_cmd	*pipe_prev;
	
}					t_token;

typedef struct s_minishell
{
	int				env_name_len;
	int				dolar_index;

	int 			pid;
	int				status;
	t_env			*first_env;
	t_env			*last_env;
	t_token			*first_cmd;	//! bu first_node diye değiştirilmelidir.
	t_token			*last_cmd;	//! bu last_node diye değiştirilmelidir. fn f2
	t_line			*first_line;
	t_line			*last_line;
	int				*dolar_array;
	char			*line;
	int				start;
	int				end;
	int				length;
	char			*result;
	char			*temp_str;
	char			*selected_str;

	//* bunlar benim pipe ve cmdler arasında gezmemi sağlayan linked listin ilk elemanları...
	t_pipe			*first_pipe;		//! sadece list freelenmeli --> token bilgisi değil
	t_pipe			*last_pipe;
	t_cmd			*first_command;		//! sadece list freelenmeli	--> token bilgisi değil
	t_cmd			*last_command;
	
	char			*heredoc_str;




	int				cmd_count;
	int				builtin_count;
	//!char			***execve_str;
	char			**path_str;		//! çalışacak komutun pathi

}					t_minishell;

# define MY_MINI_NAME "🚀🚀🚀 MINISHELL 🚀🚀🚀$> "

void				*s_malloc(t_minishell *mini, long count, size_t size);
int					ft_error(int error_num);
void				null_free(void **alloced_name);
void				loop_free(char **str);
void				pipe_free(t_minishell *mini);
void				command_free(t_minishell *mini);
int					general_free(t_minishell *mini, t_mode free_type,
						int error_num);
void				execve_str_free(t_minishell	*mini);

int					general_check(t_minishell *mini);
int					dolar_check(t_token *cmd);
t_token_type				set_token(int c, int d);
void				env_add(t_minishell *mini, char *name, char *value);
void				line_add(t_minishell *mini);
void				cmd_add(t_minishell *mini, t_status status, t_token_type type);
char				*start_end_cpy(t_minishell *mini, char *cmd_str, int start,
						int end);
void				env_list(char **env, t_minishell *mini);
void				lexer(t_minishell *mini);

void				expander(t_minishell *mini);
void				edit_list(t_minishell *mini);
void				expander_center(t_minishell *mini, t_token *cmd);
void				find_env_variables(t_minishell *mini, t_token *cmd);

int					parser(t_minishell *mini);
int					determine_fd_of_nodes(t_minishell *mini);
int					setup_redirection_fds(t_token *token, int fd_input, int fd_output);
void				creat_fd_pipe_function(t_token **cmd);
void				fd_cleanup(t_minishell *mini);

void				executor(t_minishell *mini);
void			    manage_heredoc_input(t_minishell *mini);
void				analyze_code_type(t_minishell *mini);
void				prepare_executor(t_minishell *mini);
void				check_command_with_access(t_minishell *mini);

void				process_pipe(t_minishell *mini);
void				process_redirect(t_minishell *mini, char redirect);
void				process_space(t_minishell *mini);

void				env_free(t_env *env_list);
int					is_token(char *str, int i);

// ! void    			special_parameters(t_minishell  *mini);
int					is_special(t_minishell *mini, t_token *cmd);
void				merge_strings_with_result(t_minishell *mini, t_token *cmd, int start, int end);



void				builtin(t_minishell *mini);
int					ft_echo(t_minishell *mini, t_token *token);
int					ft_pwd(t_minishell *mini);
int 				ft_env(t_minishell *mini);
int 				ft_cd(t_minishell *mini, t_token *token);


#endif