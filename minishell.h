/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/27 23:36:06 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/25 21:44:57 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdbool.h>
# include <sys/_types/_size_t.h>

# define MY_MINI_NAME "🚀🚀🚀 MINISHELL 🚀🚀🚀$> "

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

typedef enum e_token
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

typedef enum e_cmd_status
{
	CMD_FOUND,
	CMD_NOT_FOUND,
}					t_cmd_status;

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
	struct s_token	*token;
	char			**str;
	char			*path;
	struct s_cmd	*next;
	struct s_cmd	*prev;
	int				pid;
	t_cmd_status	status;
}					t_cmd;

typedef struct s_pipe
{
	struct s_token	*token;
	bool			left_cmd_exists;
	bool			right_cmd_exists;

	struct s_pipe	*next;
	struct s_pipe	*prev;
}					t_pipe;

typedef struct s_token
{
	char			*str;
	t_token_type	type;
	t_status		status;
	int				fd[2];
	struct s_token	*next;
	struct s_token	*prev;

}					t_token;

typedef struct s_minishell
{
	int				shell_status;
	int				exit_status;
	bool			handle_heredoc;

	int				env_name_len;
	int				dolar_index;

	int				pid;
	int				status;
	t_env			*first_env;
	t_env			*last_env;
	t_token			*first_cmd;
	t_token			*last_cmd;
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

	t_pipe			*first_pipe;
	t_pipe			*last_pipe;
	t_cmd			*first_command;
	t_cmd			*last_command;

	char			*heredoc_str;

	int				cmd_count;
	int				builtin_count;
	char			**path_str;
	char			**env;
	int				env_count;

}					t_minishell;

void				*s_malloc(t_minishell *mini, long count, size_t size);
char				*my_strdup(const char *s1);
char				*my_strjoin(char const *s1, char const *s2);
int					ft_error(int error_num);
void				null_free(void **alloced_name);
void				loop_free(char **str);
void				pipe_free(t_minishell *mini);
void				command_free(t_minishell *mini);
int					general_free(t_minishell *mini, t_mode free_type,
						int error_num, int exit_status);
void				execve_cmd_str_free(t_minishell *mini);
void				path_free(t_minishell *mini);

int					general_check(t_minishell *mini);
int					syntax_check(t_minishell *mini, int i);
int					token_check(t_minishell *mini, int error_num);
int					dolar_check(t_token *cmd);
t_token_type		set_token(int c, int d);
void				env_add(t_minishell *mini, char *name, char *value);
void				line_add(t_minishell *mini);
void				cmd_add(t_minishell *mini, t_status status,
						t_token_type type);
char				*start_end_cpy(t_minishell *mini, char *cmd_str, int start,
						int end);
void				env_list(char **env, t_minishell *mini);
void				lexer(t_minishell *mini);

void				expander(t_minishell *mini);
void				edit_list(t_minishell *mini);
void				tilde_expander(t_minishell *mini, t_token *cmd);
void				expander_center(t_minishell *mini, t_token *cmd);
void				find_env_variables(t_minishell *mini, t_token *cmd);

int					parser(t_minishell *mini);
void				analyze_pipe_cmds(t_minishell *mini);
int					determine_fd_of_nodes(t_minishell *mini);
int					setup_redirection_fds(t_token *token, int fd_input,
						int fd_output);
void				creat_fd_pipe_function(t_token **cmd);
void				safe_close(int fd);
void				cleanup_fds_between_pipes(t_pipe *pipe);
void				cleanup_fds_just_pipe_left(t_pipe *pipe);
void				fd_cleanup(t_minishell *mini);

void				executor(t_minishell *mini);
void				manage_heredoc_input(t_minishell *mini);
void				analyze_code_type(t_minishell *mini);
void				prepare_executor(t_minishell *mini);
void				check_command_with_access(t_minishell *mini, bool status);
void				create_path_str(t_minishell *mini);
void				management_executor(t_minishell *mini);
void				manage_fork_single_cmd(t_minishell *mini);
void				execve_with_childe(t_minishell *mini, t_cmd *cmd);

void				all_proccess_wait(t_cmd *cmd);

void				process_pipe(t_minishell *mini);
void				process_redirect(t_minishell *mini, char redirect);
void				process_space(t_minishell *mini);

void				env_free(t_env *env_list);
int					is_token(char *str, int i);

int					is_special(t_minishell *mini, t_token *cmd);
void				merge_strings_with_result(t_minishell *mini, t_token *cmd,
						int start, int end);

//!	BUILTIN
int					ft_cd(t_minishell *mini, t_token *token);
int					ft_echo(t_minishell *mini, t_token *token);
int					ft_env(t_minishell *mini);
int					ft_export(t_minishell *mini, t_token *token);
void				print_error(char *cmd);
int					ft_pwd(t_token *token);
int					ft_unset(t_minishell *mini, t_token *token);
void				ft_exit(t_minishell *mini, t_token *token);

//! BUILTIN UTILIS
int					is_there_env(t_minishell *mini, char *name);
int					single_exec_builtin(t_minishell *mini, t_token *token);
void				free_split(char **split);
int					is_any_equal(char *name);
int					env_change(t_minishell *mini, char *name);
int					is_there_env(t_minishell *mini, char *name);
void				print_error(char *cmd);
int					valid_input(char *cmd);

t_minishell			**get_mini(void);
void				handler_sigint(int signal);
void				handler_sigquit(int signal);
void				signal_base(void);

void				handle_exit_status(int *exit_status);

#endif