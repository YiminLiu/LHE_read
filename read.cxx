#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include "TFile.h"
#include "TTree.h"

void read(const char* lheFileName = "/nishome/ym-liu22/disk/Lb2JpsipK/Work/LHE/unweighted_events.lhe", const char* rootFileName = "output.root") {
    // 打开LHE文件
    std::ifstream lheFile(lheFileName);
    if (!lheFile.is_open()) {
        std::cerr << "无法打开LHE文件: " << lheFileName << std::endl;
        return;
    }

    // 创建ROOT文件和树
    TFile* outFile = new TFile(rootFileName, "RECREATE");
    TTree* tree = new TTree("eventData", "LHE Event Data");

    // 为存储动量、能量和质量创建变量
    struct ParticleData {
        double px, py, pz, e, m;
    };
    
    // 为四行粒子数据创建变量
    ParticleData P1, P2, t, tbar;
    
    // 设置分支 - 使用新的命名规则
    tree->Branch("P1_PX", &P1.px, "P1_PX/D");
    tree->Branch("P1_PY", &P1.py, "P1_PY/D");
    tree->Branch("P1_PZ", &P1.pz, "P1_PZ/D");
    tree->Branch("P1_E", &P1.e, "P1_E/D");
    tree->Branch("P1_M", &P1.m, "P1_M/D");
    
    tree->Branch("P2_PX", &P2.px, "P2_PX/D");
    tree->Branch("P2_PY", &P2.py, "P2_PY/D");
    tree->Branch("P2_PZ", &P2.pz, "P2_PZ/D");
    tree->Branch("P2_E", &P2.e, "P2_E/D");
    tree->Branch("P2_M", &P2.m, "P2_M/D");
    
    tree->Branch("t_PX", &t.px, "t_PX/D");
    tree->Branch("t_PY", &t.py, "t_PY/D");
    tree->Branch("t_PZ", &t.pz, "t_PZ/D");
    tree->Branch("t_E", &t.e, "t_E/D");
    tree->Branch("t_M", &t.m, "t_M/D");
    
    tree->Branch("tbar_PX", &tbar.px, "tbar_PX/D");
    tree->Branch("tbar_PY", &tbar.py, "tbar_PY/D");
    tree->Branch("tbar_PZ", &tbar.pz, "tbar_PZ/D");
    tree->Branch("tbar_E", &tbar.e, "tbar_E/D");
    tree->Branch("tbar_M", &tbar.m, "tbar_M/D");

    // 读取LHE文件
    std::string line;
    bool foundEvent = false;
    int lineCount = 0;
    
    // 添加一个计数器来跟踪处理的事件数量
    int eventCount = 0;
    
    while (std::getline(lheFile, line)) {
        if (line.find("<event>") != std::string::npos) {
            foundEvent = true;
            lineCount = 0;
            
            // 初始化粒子数据
            P1.px = P1.py = P1.pz = P1.e = P1.m = 0.0;
            P2.px = P2.py = P2.pz = P2.e = P2.m = 0.0;
            t.px = t.py = t.pz = t.e = t.m = 0.0;
            tbar.px = tbar.py = tbar.pz = tbar.e = tbar.m = 0.0;
            
            continue;
        }
        
        if (foundEvent) {
            lineCount++;
            
            // 跳过第一行（事件信息行）
            if (lineCount == 1) {
                continue;
            }
            
            // 处理第2-5行（四个粒子数据）
            if (lineCount >= 2 && lineCount <= 5) {
                // 解析粒子行
                std::stringstream ss(line);
                std::string token;
                std::vector<std::string> tokens;
                
                // 将行分割成单独的标记
                while (ss >> token) {
                    tokens.push_back(token);
                }
                
                // 检查我们是否有足够的标记
                if (tokens.size() >= 11) {
                    // 提取PX(6), PY(7), PZ(8), E(9), M(10)
                    switch (lineCount) {
                        case 2: // 第二行 - P1
                            P1.px = std::stod(tokens[6]);
                            P1.py = std::stod(tokens[7]);
                            P1.pz = std::stod(tokens[8]);
                            P1.e = std::stod(tokens[9]);
                            P1.m = std::stod(tokens[10]);
                            break;
                        case 3: // 第三行 - P2
                            P2.px = std::stod(tokens[6]);
                            P2.py = std::stod(tokens[7]);
                            P2.pz = std::stod(tokens[8]);
                            P2.e = std::stod(tokens[9]);
                            P2.m = std::stod(tokens[10]);
                            break;
                        case 4: // 第四行 - t
                            t.px = std::stod(tokens[6]);
                            t.py = std::stod(tokens[7]);
                            t.pz = std::stod(tokens[8]);
                            t.e = std::stod(tokens[9]);
                            t.m = std::stod(tokens[10]);
                            break;
                        case 5: // 第五行 - tbar
                            tbar.px = std::stod(tokens[6]);
                            tbar.py = std::stod(tokens[7]);
                            tbar.pz = std::stod(tokens[8]);
                            tbar.e = std::stod(tokens[9]);
                            tbar.m = std::stod(tokens[10]);
                            
                            // 当读取完四个粒子后，填充树
                            tree->Fill();
                            break;
                    }
                }
            }
        }
        
        if (line.find("</event>") != std::string::npos) {
            foundEvent = false;
            // 在处理完一个事件后增加计数
            eventCount++;
            // 可选：每处理100个事件打印一次进度
            if (eventCount % 100 == 0) {
                std::cout << "已处理 " << eventCount << " 个事件..." << std::endl;
            }
        }
    }

    // 写入ROOT文件并关闭
    outFile->Write();
    outFile->Close();
    
    // 在程序结束时打印总共处理的事件数量
    std::cout << "处理完成，共处理了 " << eventCount << " 个事件，数据已保存到 " << rootFileName << std::endl;
}