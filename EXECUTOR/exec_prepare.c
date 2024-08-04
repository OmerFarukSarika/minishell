/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_prepare.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/01 20:24:50 by agungor           #+#    #+#             */
/*   Updated: 2024/08/04 13:03:32 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

//!	double pointer ifadesinin argvlerinin herbiri için alanın tahsisi yapılmayıp linked list üzerindeki alan kullanılabilir.
//! fakat double pointer freelenirken içerisindeki alanların freelenmemesi gerekmektedir.
//* diğer çözüm ise ft_strdup ile alan açıp double pointer freelemesi gerekmektedir.



/* 
	*	girilen command single ve builtinse main process ile çalışmalı.
	*	builtinler main process ile çalışmalı. 
	*	builtinler main process ile çalışmalı.


	!	bash-3.2$ cd TEST/ | pwd
	!	/Users/agungor/Desktop/Shell_Master25
	!	bash-3.2$ pwd
	!	/Users/agungor/Desktop/Shell_Master25
	
	*	diğer komutlar fork açılarak execve ile çalışılmalı --> kriktik olarak fork yeni bir process olduğu için "içide bir free sistemi çağrılmalıdır."

	* PATH araması yapılmalı



	* ENV tekrardan double pointer noktasına geri çekilmeli	---> name=value ikilisi sağlanmaz ise eklenmemeli 

	
	
 */

/* static void	edit_list_for_execve_parameters(t_token	*token)
{
	
} */

static void	prepare_execve_args(t_minishell	*mini)
{
	bool	flag;
	int		i;
	int		j;
	t_token	*token;

	i = 0;
	token = mini->first_cmd;
	while(token)
	{
		j = -1;
		flag = true;
		while(token && token->type != PIPE)
		{
			if (token->type == BUILTIN)
				flag = false;
			else if ((token->type == CMD || token->type == WORD) && flag)						
				mini->execve_str[i][++j] = token->str; //* burası line içerisindeki yakalanmış olan ilk cmd nin tutulup execve_str[0][0] ifadesine atanmasıdır. daha sonradan da soldaki en başa atmamız gerekmektedir.
			token = token->next;
		}
		if (token)			
			token = token->next;
		if (flag)
			i++;
	}
	i = -1;
	while (mini->execve_str[++i])
	{
		j = -1;
		printf("\n");
		printf("%d", i);
		printf("\n");
		while (i < mini->cmd_count && mini->execve_str[i][++j])
		{
			printf("%s\n", mini->execve_str[i][j]);
		}
	}
}


static void  allocate_execve_cmd(t_minishell *mini)
{
	bool	flag;
	int		i;
	int		argc;
	t_token	*token;
	
	i = -1;
	token = mini->first_cmd;
	mini->execve_str = s_malloc(mini, mini->cmd_count + 1, sizeof(char ***));
	while (token)
	{
		argc = 0;
		flag = true;
		while (token && token->type != PIPE)
		{
			if (token->type == BUILTIN)
				flag = false;
			else if ((token->type == CMD || token->type == WORD) && flag)
				argc++;
			token = token->next;
		}
		if (argc)
			mini->execve_str[++i] = s_malloc(mini, argc + 1, sizeof(char **));
		if (token)
			token = token->next;
	}	
}

void	prepare_executor(t_minishell *mini)
{
	write(1, "PREPARE_EXECUTOR_START\n", 24);
	if(mini->cmd_count > 0)
	{	
		allocate_execve_cmd(mini);
		prepare_execve_args(mini);
		//* fork üzerinden çalışacak execve
	}
}
