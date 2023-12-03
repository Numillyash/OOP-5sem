
clients::client::client(handle_t IDL_handle,handle_t token)
	:IDL_handle(IDL_handle)
	,token(token)
{}


clients::clients():cnt_clients(0)
{} 
bool clients::AddClient(handle_t IDL_handle,char* login,char* password)
{
	if (cnt_clients > 100)
		return false;
	handle_t token;
	int res = LogonUser((LPCWSTR)login, NULL,(LPCWSTR) password, LOGON32_LOGON_NETWORK, LOGON32_PROVIDER_DEFAULT, &token);
	if (!res)
	{
		printf("LogonUser error %d\n", GetLastError());
		return false;
	}
	clients[cnt_clients].IDL_handle = IDL_handle;
	clients[cnt_clients].token = token;
	++cnt_clients;
}
handle_t clients::GetClientToken(handle_t IDL_handle)
{
	for (int i = 0; i < cnt_clients; ++i)
	{
		if (clients[i].IDL_handle == IDL_handle)
			return clients[i].token;
	}
	return NULL;
}

