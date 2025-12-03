#pragma once

#include <websocketpp/config/asio_no_tls.hpp>
#include <websocketpp/server.hpp>
#include <json.hpp>
#include <set>
#include <mutex>
#include <thread>

typedef websocketpp::server<websocketpp::config::asio> WebSocketServer;

class GazeWebSocketServer {
private:
    WebSocketServer server;
    std::set<websocketpp::connection_hdl, std::owner_less<websocketpp::connection_hdl>> connections;
    std::mutex connection_lock;
    std::thread server_thread;
    int port;

public:
    GazeWebSocketServer(int p = 9002) : port(p) {
        server.init_asio();
        server.set_reuse_addr(true);
        
        server.set_open_handler([this](websocketpp::connection_hdl hdl) {
            std::lock_guard<std::mutex> guard(connection_lock);
            connections.insert(hdl);
            std::cout << "Client connected" << std::endl;
        });
        
        server.set_close_handler([this](websocketpp::connection_hdl hdl) {
            std::lock_guard<std::mutex> guard(connection_lock);
            connections.erase(hdl);
            std::cout << "Client disconnected" << std::endl;
        });
    }

    void start() {
        server.listen(port);
        server.start_accept();
        server_thread = std::thread([this]() {
            server.run();
        });
        std::cout << "WebSocket server started on port " << port << std::endl;
    }

    void stop() {
        server.stop();
        if (server_thread.joinable()) {
            server_thread.join();
        }
    }

    void sendGazeData(float leftEyeX, float leftEyeY, float rightEyeX, float rightEyeY) {
        nlohmann::json data = {
            {"type", "gaze"},
            {"timestamp", std::chrono::system_clock::now().time_since_epoch().count()},
            {"leftEye", {{"x", leftEyeX}, {"y", leftEyeY}}},
            {"rightEye", {{"x", rightEyeX}, {"y", rightEyeY}}}
        };
        
        std::string message = data.dump();
        
        std::lock_guard<std::mutex> guard(connection_lock);
        for (auto it : connections) {
            try {
                server.send(it, message, websocketpp::frame::opcode::text);
            } catch (const std::exception& e) {
                std::cerr << "Error sending data: " << e.what() << std::endl;
            }
        }
    }

    ~GazeWebSocketServer() {
        stop();
    }
};