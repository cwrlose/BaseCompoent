/*
 *  a wrap for non-block socket class for Windows, LINUX and MacOS X platform
 */

#ifndef __SOCKET_H__
#define __SOCKET_H__

#include "ostype.h"
#include "util.h"


//状态
enum
{
	SOCKET_STATE_IDLE,
	SOCKET_STATE_LISTENING,
	SOCKET_STATE_CONNECTING,
	SOCKET_STATE_CONNECTED,
	SOCKET_STATE_CLOSING
};

class CBaseSocket : public CRefObject // 这个类通常被用作其他需要自动内存管理的类的基类。
{

public:
	CBaseSocket();

	virtual ~CBaseSocket();

	SOCKET GetSocket() { return m_socket; }//返回句柄
	void SetSocket(SOCKET fd) { m_socket = fd; }//设置句柄
	void SetState(uint8_t state) { m_state = state; }//设置状态

	void SetCallback(callback_t callback) { m_callback = callback; }//设置回调
	void SetCallbackData(void *data) { m_callback_data = data; }//设置上下文
	void SetRemoteIP(char *ip) { m_remote_ip = ip; }//设置远程ip
	void SetRemotePort(uint16_t port) { m_remote_port = port; }//设置远程端口
	void SetSendBufSize(uint32_t send_size);//设置缓冲大小
	void SetRecvBufSize(uint32_t recv_size);//

	const char *GetRemoteIP() { return m_remote_ip.c_str(); }
	uint16_t GetRemotePort() { return m_remote_port; }
	const char *GetLocalIP() { return m_local_ip.c_str(); }
	uint16_t GetLocalPort() { return m_local_port; }

public:
	int Listen(
		const char *server_ip,
		uint16_t port,
		callback_t callback,
		void *callback_data);

	net_handle_t Connect(
		const char *server_ip,
		uint16_t port,
		callback_t callback,
		void *callback_data);

	int Send(void *buf, int len);

	int Recv(void *buf, int len);

	int Close();

public:
//这个函数在 I/O 多路复用机制 检测到 Socket 句柄上有 可读事件 时被调用
//SOCKET_STATE_LISTENING	新连接到达	调用 _AcceptNewSocket() 接受连接 
//通知应用层有新连接到来读取数据
	void OnRead();
//这个函数在 I/O 多路复用机制 检测到 Socket 句柄上有 可写事件 时被调用。它的作用是区分处理 异步连接结果 还是 数据发送阻塞解除
//通知上层应用 发送缓冲区已空闲，可以继续发送之前阻塞的数据。
	void OnWrite();
//这个函数在 Socket 被关闭时被调用。它的作用是通知应用层 Socket 已经被关闭，释放资源。
	void OnClose();

private:
	int _GetErrorCode();//获取错误码
	bool _IsBlock(int error_code);//判断是否是阻塞错误

	void _SetNonblock(SOCKET fd);//设置阻塞
	void _SetReuseAddr(SOCKET fd);//设置复用地址 允许 Socket 在其端口处于 TIME_WAIT 状态时，可以立即重新绑定并监听。
	void _SetNoDelay(SOCKET fd);//设置TCP_NODELAY选项，关闭Nagle算法，立即发送数据。
	void _SetAddr(const char *ip, const uint16_t port, sockaddr_in *pAddr);//设置地址

	void _AcceptNewSocket();//处理新连接到来

private:
	string m_remote_ip;
	uint16_t m_remote_port;
	string m_local_ip;
	uint16_t m_local_port;

	callback_t m_callback;//callback_t 定义了一个 回调函数 的标准签名（函数原型）
	void *m_callback_data;//设置上下文

	uint8_t m_state;
	SOCKET m_socket;
};

CBaseSocket *FindBaseSocket(net_handle_t fd);

#endif
