/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_run.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: osarikay <osarikay@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/01 20:24:50 by agungor           #+#    #+#             */
/*   Updated: 2024/08/02 14:34:46 by osarikay         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"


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
/* 
void	exec_run(t_minishell *mini)
{
	int	pid;
	t_token	*token;

	token = mini->first_cmd;
	while(token)
	{
		if (toke)
	}
} */