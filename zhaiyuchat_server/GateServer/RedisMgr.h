#pragma once

#include "const.h"

class RedisConPool {
public:
    RedisConPool(size_t poolSize, const char* host, int port, const char* pwd)
        : poolSize_(poolSize), host_(host), port_(port), b_stop_(false) {
        for (size_t i = 0; i < poolSize_; ++i) {
            auto* context = redisConnect(host, port);
            if (context == nullptr || context->err != 0) {
                if (context != nullptr) {
                    redisFree(context);
                }
                continue;
            }

            auto reply = (redisReply*)redisCommand(context, "AUTH %s", pwd);
            if (reply == nullptr || reply->type == REDIS_REPLY_ERROR) {
                std::cout << "认证失败" << std::endl;
                //执行失败 释放redisCommand执行后返回的redisReply所占用的内存
                freeReplyObject(reply);
                redisFree(context);
                continue;
            }

            //执行成功 释放redisCommand执行后返回的redisReply所占用的内存
            freeReplyObject(reply);
            std::cout << "认证成功" << std::endl;
            contexts_.push(context);
        }
    }

    ~RedisConPool() {
        std::lock_guard<std::mutex> lock(mutex_);
        while (!contexts_.empty()) {
            redisFree(contexts_.front());
            contexts_.pop();
        }
    }

    redisContext* getContext() {
        std::unique_lock<std::mutex> lock(mutex_);
        cond_.wait(lock, [this] {
            //如果连接池被关闭，直接返回true，接下来的逻辑会返回nullptr
            if (b_stop_) {
                return true;
            }
            //如果连接池不为空，返回true
            return !contexts_.empty();
        });
        if (b_stop_) {
            return  nullptr;
        }
        auto* context = contexts_.front();
        contexts_.pop();
        return context;
    }

    void returnContext(redisContext* context) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (b_stop_) {
            redisFree(context);
            return;
        }
        contexts_.push(context);
        cond_.notify_one();
    }

    void Close() {
        b_stop_ = true;
        cond_.notify_all();
    }

private:
    std::atomic<bool> b_stop_;
    size_t poolSize_;
    const char* host_;
    int port_;
    std::queue<redisContext*> contexts_;
    std::mutex mutex_;
    std::condition_variable cond_;
};

class RedisMgr:public Singleton<RedisMgr>
{
    friend class Singleton<RedisMgr>;
public:
    ~RedisMgr();
    bool Get(const std::string& key, std::string& value);
    bool Set(const std::string& key, const std::string& value);
    bool LPush(const std::string& key, const std::string& value);
    bool LPop(const std::string& key, std::string& value);
    bool RPush(const std::string& key, const std::string& value);
    bool RPop(const std::string& key, std::string& value);
    bool HSet(const std::string& key, const std::string& hkey, const std::string& value);
    bool HSet(const char* key, const char* hkey, const char* hvalue, size_t hvaluelen);
    std::string HGet(const std::string& key, const std::string& hkey);
    bool Del(const std::string& key);
    bool ExistsKey(const std::string& key);
    void Close();
private:
    RedisMgr();

    std::unique_ptr<RedisConPool> _con_pool;

};

