#pragma once

#include <grpcpp/grpcpp.h>
#include "message.grpc.pb.h"
#include "const.h"
#include "Singleton.h"

using grpc::Channel;
using grpc::Status;
using grpc::ClientContext;

using message::GetVerifyReq;
using message::GetVerifyRsp;
using message::VerifyService;

class RPCConPool {
public:
	RPCConPool(size_t poolsize, std::string host, std::string port) :
		poolSize_(poolsize), host_(host), port_(port), b_stop_(false) {
		for (size_t i = 0; i < poolSize_; ++i) {
			std::shared_ptr<Channel> channel = grpc::CreateChannel(host_ + ":" + port_,
				grpc::InsecureChannelCredentials());
			connections_.push(VerifyService::NewStub(channel));
		}
	}
	~RPCConPool() {
		std::lock_guard<std::mutex> lock(mutex_);
		Close();
		while (!connections_.empty()) {
			connections_.pop();
		}
	}

	void Close() {
		b_stop_ = true;
		cond_.notify_all();
	}

	//将连接池中的连接取出，使用完后需要调用returnConnection将连接放回连接池
	std::unique_ptr<VerifyService::Stub> getConnection() {
		std::unique_lock<std::mutex> lock(mutex_);
		cond_.wait(lock, [this]() {
			//如果连接池被关闭，直接返回true，接下来的逻辑会返回nullptr
			if (b_stop_) {
				return true;
			}
			//如果连接池不为空，返回true
			return !connections_.empty();
		});

		if (b_stop_) {
			return nullptr;
		}

		auto connection = std::move(connections_.front());
		connections_.pop();
		return connection;
	}

	//将连接放回连接池
	void returnConnection(std::unique_ptr<VerifyService::Stub> connection) {
		std::lock_guard<std::mutex> lock(mutex_);
		if (b_stop_) {
			return;
		}

		connections_.push(std::move(connection));
		cond_.notify_one();
	}
private:
	std::atomic<bool> b_stop_;
	size_t poolSize_;
	std::string host_;
	std::string port_;
	std::queue<std::unique_ptr<VerifyService::Stub>> connections_;
	std::condition_variable cond_;
	std::mutex mutex_;
};

class VerifyGrpcClient:public Singleton<VerifyGrpcClient>
{
	friend class Singleton<VerifyGrpcClient>;
public:
	GetVerifyRsp GetVerifyCode(std::string email);

private:
	VerifyGrpcClient();
	std::unique_ptr<RPCConPool> pool_;
};

