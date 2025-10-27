/**
 * 智能消防预警系统 - 主控制模块
 * 负责界面切换、MQTT集成和全局控制
 */

class FireAlarmSystem {
    constructor() {
        this.currentView = 'graphics';  // 'graphics' 或 'data'
        this.mqttClient = null;
        this.chartMonitor = null;
        this.controlPanel = null;
        this.isInitialized = false;
        
        // 系统状态
        this.systemStatus = {
            alarmLevel: 0,  // 0: 正常, 1: 一级, 2: 二级, 3: 三级
            temperature: 0,
            humidity: 0,
            smoke: 0,
            lastUpdate: null
        };
        
        this.init();
    }

    init() {
        console.log('=== 智能消防预警系统初始化 ===');
        
        // 等待所有组件加载完成
        if (document.readyState === 'loading') {
            document.addEventListener('DOMContentLoaded', () => this.setupSystem());
        } else {
            this.setupSystem();
        }
    }
    
    setupSystem() {
        // 获取组件引用
        this.mqttClient = window.mqttClientManager;
        this.chartMonitor = window.chartMonitor;
        // 监听图表监控器就绪事件，进行延迟绑定
        window.addEventListener('chartMonitorReady', (e) => {
            if (!this.chartMonitor && e?.detail) {
                this.chartMonitor = e.detail;
                console.log('✓ 已通过事件绑定图表监控器');
            }
        });
        // 若图表监控器尚未就绪，启用延迟绑定，最多等待5秒
        if (!this.chartMonitor) {
            const tryAttachStartMs = Date.now();
            const tryAttachTimer = setInterval(() => {
                if (window.chartMonitor) {
                    this.chartMonitor = window.chartMonitor;
                    clearInterval(tryAttachTimer);
                    console.log('✓ 已连接图表监控器 (延迟绑定)');
                } else if (Date.now() - tryAttachStartMs > 5000) {
                    clearInterval(tryAttachTimer);
                    console.warn('⚠️ 图表监控器未在预期时间内就绪');
                }
            }, 200);
        }
        this.controlPanel = window.controlPanel;
        
        // 设置界面切换
        this.setupViewSwitching();
        
        // 设置MQTT事件监听
        this.setupMQTTListeners();
        
        // 设置MQTT控制面板
        this.setupMQTTControlPanel();
        
        // 设置传感器数据更新
        this.setupSensorDataHandling();
        
        // 设置烟雾警报检测
        this.setupSmokeAlarmDetection();
        
        this.isInitialized = true;
        console.log('✓ 系统初始化完成');
        
        // 显示欢迎消息
        this.showWelcomeMessage();
    }
    
    /**
     * 设置界面切换功能
     */
    setupViewSwitching() {
        const btnGraphics = document.getElementById('btn-graphics');
        const btnData = document.getElementById('btn-data');
        const graphicsView = document.getElementById('graphics-view');
        const dataView = document.getElementById('data-view');
        
        if (btnGraphics && btnData && graphicsView && dataView) {
            btnGraphics.addEventListener('click', () => {
                this.switchView('graphics');
            });
            
            btnData.addEventListener('click', () => {
                this.switchView('data');
            });
            
            console.log('✓ 界面切换功能已设置');
        }
    }
    
    /**
     * 切换界面
     */
    switchView(viewName) {
        const btnGraphics = document.getElementById('btn-graphics');
        const btnData = document.getElementById('btn-data');
        const graphicsView = document.getElementById('graphics-view');
        const dataView = document.getElementById('data-view');
        
        // 检查元素是否存在
        if (!btnGraphics || !btnData || !graphicsView || !dataView) {
            console.error('切换界面失败: 找不到必要的DOM元素');
            return;
        }
        
        // 先移除所有active状态
        btnGraphics.classList.remove('active');
        btnData.classList.remove('active');
        graphicsView.classList.remove('active');
        dataView.classList.remove('active');
        
        // 更新当前视图
        this.currentView = viewName;

        if (viewName === 'graphics') {
            // 切换到图形显示界面
            btnGraphics.classList.add('active');
            graphicsView.classList.add('active');
            console.log('✓ 已切换到图形显示界面');
        } else if (viewName === 'data') {
            // 切换到数据显示界面
            btnData.classList.add('active');
            dataView.classList.add('active');
            console.log('✓ 已切换到数据显示界面');
        }
        
        // 触发自定义事件，通知其他组件视图已切换
        window.dispatchEvent(new CustomEvent('viewChanged', { 
            detail: { view: viewName } 
        }));
    }
    
    /**
     * 设置MQTT事件监听
     */
    setupMQTTListeners() {
        if (!this.mqttClient) return;
        
        // 连接成功
        this.mqttClient.on('onConnected', () => {
            console.log('MQTT已连接');
            this.updateMQTTStatus(true);
            this.addMessageToLog('MQTT连接成功', 'success');
        });
        
        // 连接断开
        this.mqttClient.on('onDisconnected', () => {
            console.log('MQTT已断开');
            this.updateMQTTStatus(false);
            this.addMessageToLog('MQTT连接已断开', 'warning');
        });
        
        // 连接错误
        this.mqttClient.on('onConnectionError', (error) => {
            console.error('MQTT连接错误:', error);
            this.updateMQTTStatus(false);
            this.addMessageToLog(`MQTT连接错误: ${error}`, 'error');
        });
        
        // 接收到消息
        this.mqttClient.on('onMessageReceived', ({ topic, message }) => {
            this.addMessageToLog(`[${topic}] ${message}`, 'info');
        });
        
        // 接收到传感器数据
        this.mqttClient.on('onSensorDataReceived', (data) => {
            this.handleSensorData(data);
        });
        
        // 接收到控制命令
        this.mqttClient.on('onCommandReceived', (data) => {
            this.handleControlCommand(data);
        });
        
        console.log('✓ MQTT事件监听已设置');
    }
    
    /**
     * 设置MQTT控制面板
     */
    setupMQTTControlPanel() {
        const btnConnect = document.getElementById('btn-mqtt-connect');
        const btnDisconnect = document.getElementById('btn-mqtt-disconnect');
        
        if (btnConnect) {
            btnConnect.addEventListener('click', () => {
                this.connectMQTT();
            });
        }
        
        if (btnDisconnect) {
            btnDisconnect.addEventListener('click', () => {
                this.disconnectMQTT();
            });
        }
        
        console.log('✓ MQTT控制面板已设置');
    }
    
    /**
     * 连接MQTT
     */
    connectMQTT() {
        if (!this.mqttClient) {
            console.error('MQTT客户端未初始化');
            return;
        }
        
        const host = document.getElementById('mqtt-host')?.value || '120.55.7.128';
        const port = document.getElementById('mqtt-port')?.value || '8083';
        const username = document.getElementById('mqtt-username')?.value || 'MQTT1';
        const password = document.getElementById('mqtt-password')?.value || '123456';
        
        const config = { host, port, username, password };
        
        console.log('开始连接MQTT...', config);
        this.mqttClient.connect(config);
    }
    
    /**
     * 断开MQTT
     */
    disconnectMQTT() {
        if (!this.mqttClient) return;
        
        this.mqttClient.disconnect();
    }
    
    /**
     * 更新MQTT状态显示
     */
    updateMQTTStatus(isConnected) {
        const statusDot = document.getElementById('mqtt-status');
        const btnConnect = document.getElementById('btn-mqtt-connect');
        const btnDisconnect = document.getElementById('btn-mqtt-disconnect');
        
        if (statusDot) {
            statusDot.textContent = isConnected ? '已连接' : '未连接';
            statusDot.className = isConnected ? 'mqtt-status connected' : 'mqtt-status disconnected';
        }
        
        if (btnConnect) {
            btnConnect.disabled = isConnected;
        }
        
        if (btnDisconnect) {
            btnDisconnect.disabled = !isConnected;
        }
    }
    
    /**
     * 添加消息到日志
     */
    addMessageToLog(message, type = 'info') {
        const logElement = document.getElementById('mqtt-message-log');
        if (!logElement) return;
        
        const timestamp = new Date().toLocaleTimeString();
        const logEntry = document.createElement('div');
        logEntry.className = `log-entry log-${type}`;
        logEntry.textContent = `[${timestamp}] ${message}`;
        
        logElement.insertBefore(logEntry, logElement.firstChild);
        
        // 限制日志条目数量
        while (logElement.children.length > 100) {
            logElement.removeChild(logElement.lastChild);
        }
    }

    /**
     * 设置传感器数据处理
     */
    setupSensorDataHandling() {
        // 数据处理已在MQTT监听器中设置
        console.log('✓ 传感器数据处理已设置');
    }
    
    /**
     * 处理传感器数据
     */
    handleSensorData(data) {
        console.log('🔄 Main.handleSensorData 收到数据:', data);
        
        // 更新系统状态
        if (data.temp !== undefined) {
            this.systemStatus.temperature = data.temp;
            console.log(`  ✓ 系统状态更新 - 温度: ${data.temp}°C`);
        }
        if (data.hum !== undefined) {
            this.systemStatus.humidity = data.hum;
            console.log(`  ✓ 系统状态更新 - 湿度: ${data.hum}%`);
        }
        if (data.smoke !== undefined) {
            this.systemStatus.smoke = data.smoke;
            console.log(`  ✓ 系统状态更新 - 烟雾: ${data.smoke}`);
        }
        this.systemStatus.lastUpdate = new Date();
        
        // 更新温度显示器 (图形界面)
        if (this.currentView === 'graphics') {
            this.updateTemperatureMonitor(this.systemStatus.temperature);
            console.log('  ✓ 温度监控器已更新');
        }
        
        // 确保已绑定图表监控器（处理初始化先后顺序问题）
        if (!this.chartMonitor && window.chartMonitor) {
            this.chartMonitor = window.chartMonitor;
            console.log('  ✓ 已自动绑定图表监控器');
        }

        // 更新图表监控器 (数据界面 - 如果启用了MQTT模式)
        if (this.chartMonitor && this.chartMonitor.mqttDataMode) {
            console.log('  🔄 准备更新图表，MQTT模式已启用');
            this.chartMonitor.updateWithMQTTData(data);
            console.log('  ✓ 图表更新请求已发送');
        } else {
            if (!this.chartMonitor) {
                console.log('  ⚠️ 图表监控器未初始化');
            } else if (!this.chartMonitor.mqttDataMode) {
                console.log('  ⚠️ MQTT数据模式未启用，当前模式:', this.chartMonitor.mqttDataMode ? 'MQTT' : '模拟');
            }
        }
        
        // 检查烟雾警报
        this.checkSmokeAlarm(this.systemStatus.smoke);
    }
    
    /**
     * 更新温度监控器显示
     */
    updateTemperatureMonitor(temperature) {
        const tempValue = document.getElementById('temp-monitor-value');
        const trendIndicator = document.getElementById('temp-trend');
        
        if (tempValue && temperature !== null && temperature !== undefined) {
            tempValue.textContent = temperature.toFixed(1);
            
            // 更新趋势指示器
            if (trendIndicator) {
                const trendIcon = trendIndicator.querySelector('.trend-icon');
                const trendText = trendIndicator.querySelector('.trend-text');
                
                // 简单的趋势判断（可以基于历史数据改进）
                if (temperature > 40) {
                    if (trendIcon) trendIcon.textContent = '↑';
                    if (trendText) trendText.textContent = '上升';
                    trendIndicator.className = 'trend-indicator rising';
                } else if (temperature < 20) {
                    if (trendIcon) trendIcon.textContent = '↓';
                    if (trendText) trendText.textContent = '下降';
                    trendIndicator.className = 'trend-indicator falling';
                } else {
                    if (trendIcon) trendIcon.textContent = '→';
                    if (trendText) trendText.textContent = '稳定';
                    trendIndicator.className = 'trend-indicator stable';
                }
            }
        }
    }

    /**
     * 处理控制命令
     */
    handleControlCommand(data) {
        console.log('🎮 [Main] handleControlCommand 被调用');
        console.log('🎮 [Main] 接收到控制命令:', JSON.stringify(data));
        console.log('🎮 [Main] this.controlPanel 存在吗?', !!this.controlPanel);
        
        // 如果控制面板存在，更新开关状态
        if (this.controlPanel) {
            console.log('🎮 [Main] 准备调用 updateSwitchesFromMQTT...');
            this.controlPanel.updateSwitchesFromMQTT(data);
            console.log('🎮 [Main] updateSwitchesFromMQTT 调用完成');
        } else {
            console.error('🎮 [Main] ❌ controlPanel 不存在！');
        }
    }

    /**
     * 设置烟雾警报检测
     */
    setupSmokeAlarmDetection() {
        // 烟雾警报检测在 checkSmokeAlarm 方法中实现
        console.log('✓ 烟雾警报检测已设置');
    }
    
    /**
     * 检查烟雾警报等级
     */
    checkSmokeAlarm(smokeLevel) {
        if (smokeLevel === null || smokeLevel === undefined) return;
        
        let alarmLevel = 0;
        let alarmText = '系统正常';
        
        // 三级警报判断
        if (smokeLevel > 100) {
            alarmLevel = 3;
            alarmText = '三级警报：严重烟雾！';
        } else if (smokeLevel > 50) {
            alarmLevel = 2;
            alarmText = '二级警报：中度烟雾';
        } else if (smokeLevel > 20) {
            alarmLevel = 1;
            alarmText = '一级警报：轻度烟雾';
        }
        
        // 更新警报等级
        if (alarmLevel !== this.systemStatus.alarmLevel) {
            this.systemStatus.alarmLevel = alarmLevel;
            this.updateAlarmDisplays(alarmLevel, alarmText);
            
            // 记录日志
            if (alarmLevel > 0) {
                this.addMessageToLog(alarmText, 'error');
            }
        }
    }
    
    /**
     * 更新警报显示器
     */
    updateAlarmDisplays(level, text) {
        // 更新各级警报显示器
        for (let i = 1; i <= 3; i++) {
            const display = document.getElementById(`alarm-display-${i}`);
            if (!display) continue;
            
            const statusText = display.querySelector('.status-text');
            const statusIndicator = display.querySelector('.status-indicator');
            
            if (level >= i) {
                // 激活此级别的警报
                display.classList.add('alarm-active');
                display.classList.add(`alarm-level-${i}`);
                if (statusText) statusText.textContent = text;
                
                // 闪烁效果（三级警报）
                if (level === 3 && i === 3) {
                    display.classList.add('alarm-flash');
                }
            } else {
                // 恢复正常
                display.classList.remove('alarm-active', 'alarm-flash');
                display.classList.remove(`alarm-level-${i}`);
                if (statusText) statusText.textContent = '系统正常';
            }
        }
    }
    
    /**
     * 显示欢迎消息
     */
    showWelcomeMessage() {
        const welcomeMsg = `
===========================================
🔥 智能消防预警系统 Web版
===========================================
✓ 系统已就绪
✓ MQTT客户端已初始化
✓ 图表监控已准备
✓ 控制面板已加载

使用说明:
1. 点击"连接"按钮连接到MQTT服务器
2. 使用顶部按钮切换"图形显示"和"数据显示"界面
3. 在图形界面中查看警报状态和操作控制开关
4. 在数据界面中查看实时传感器数据图表

快捷键:
- Ctrl+1: 切换到图形显示
- Ctrl+2: 切换到数据显示
===========================================
        `;
        
        console.log(welcomeMsg);
        
        setTimeout(() => {
            this.addMessageToLog('系统已就绪，请连接MQTT服务器开始监控', 'success');
        }, 500);
    }
    
    /**
     * 获取系统状态
     */
    getSystemStatus() {
        return { ...this.systemStatus };
    }
    
    /**
     * 显示通知
     */
    showNotification(message, type = 'info') {
        console.log(`[${type.toUpperCase()}] ${message}`);
        this.addMessageToLog(message, type);
    }
}

// 创建全局系统实例
window.fireAlarmSystem = null;

// 页面加载完成后初始化
document.addEventListener('DOMContentLoaded', () => {
    window.fireAlarmSystem = new FireAlarmSystem();
});

// 添加快捷键支持
document.addEventListener('keydown', (event) => {
    if (event.ctrlKey) {
        if (event.key === '1') {
            event.preventDefault();
            if (window.fireAlarmSystem) {
                window.fireAlarmSystem.switchView('graphics');
            }
        } else if (event.key === '2') {
            event.preventDefault();
            if (window.fireAlarmSystem) {
                window.fireAlarmSystem.switchView('data');
            }
        }
    }
});

// ==================== 测试功能函数 ====================

/**
 * 添加测试结果到显示区域
 * @param {string} message - 测试消息
 * @param {string} type - 消息类型 (success, error, info, warning)
 */
function addTestResult(message, type = 'info') {
    const resultsDiv = document.getElementById('test-results');
    if (!resultsDiv) return;
    
    const resultItem = document.createElement('div');
    resultItem.className = `test-result-item ${type}`;
    
    const time = new Date().toLocaleTimeString('zh-CN', { hour12: false });
    const timeSpan = document.createElement('span');
    timeSpan.className = 'test-result-time';
    timeSpan.textContent = `[${time}]`;
    
    const messageSpan = document.createElement('span');
    messageSpan.textContent = message;
    
    resultItem.appendChild(timeSpan);
    resultItem.appendChild(messageSpan);
    
    // 新消息添加到顶部
    resultsDiv.insertBefore(resultItem, resultsDiv.firstChild);
    
    // 限制最多显示50条消息
    while (resultsDiv.children.length > 50) {
        resultsDiv.removeChild(resultsDiv.lastChild);
        }
    }

    /**
 * 测试MQTT连接状态
 */
function testConnection() {
    addTestResult('=== 开始连接测试 ===', 'info');
    
    // 检查MQTT实例是否存在
    if (!window.fireAlarmSystem) {
        addTestResult('系统未初始化', 'error');
        return;
    }
    
    const mqttClient = window.mqttClientManager;
    if (!mqttClient) {
        addTestResult('MQTT客户端未创建', 'error');
        return;
    }
    
    // 获取配置信息
    const host = document.getElementById('mqtt-host')?.value || '未设置';
    const port = document.getElementById('mqtt-port')?.value || '未设置';
    const username = document.getElementById('mqtt-username')?.value || '未设置';
    
    addTestResult(`服务器: ${host}`, 'info');
    addTestResult(`端口: ${port}`, 'info');
    addTestResult(`用户名: ${username}`, 'info');
    
    // 检查连接状态
    if (mqttClient.isConnected) {
        addTestResult('MQTT连接正常', 'success');
        addTestResult(`客户端ID: ${mqttClient.clientId}`, 'info');
        
        // 测试订阅主题
        const topics = [
            'fire_alarm/temperature',
            'fire_alarm/alarm1',
            'fire_alarm/alarm2',
            'fire_alarm/alarm3'
        ];
        
        addTestResult('已订阅主题:', 'info');
        topics.forEach(topic => {
            addTestResult(`  • ${topic}`, 'success');
        });
    } else {
        addTestResult('MQTT未连接', 'warning');
        addTestResult('请先点击"连接"按钮建立连接', 'info');
    }
    
    addTestResult('=== 连接测试完成 ===', 'info');
}

/**
 * 测试消息发送功能
 */
function testPublish() {
    addTestResult('=== 开始发送测试 ===', 'info');
    
    if (!window.fireAlarmSystem) {
        addTestResult('系统未初始化', 'error');
        return;
    }
    
    const mqttClient = window.mqttClientManager;
    if (!mqttClient || !mqttClient.isConnected) {
        addTestResult('请先连接MQTT服务器', 'error');
        return;
    }
    
    // 测试发送温度数据
    const testTemp = (Math.random() * 30 + 20).toFixed(2);
    const tempTopic = 'fire_alarm/temperature';
    const tempMessage = JSON.stringify({
        temperature: parseFloat(testTemp),
        timestamp: Date.now()
    });
    
    try {
        mqttClient.publish(tempTopic, tempMessage);
        addTestResult(`发送温度数据: ${testTemp}°C`, 'success');
        addTestResult(`主题: ${tempTopic}`, 'info');
    } catch (error) {
        addTestResult(`发送失败: ${error.message}`, 'error');
    }
    
    // 测试发送警报状态
    setTimeout(() => {
        const alarmNum = Math.floor(Math.random() * 3) + 1;
        const alarmTopic = `fire_alarm/alarm${alarmNum}`;
        const alarmStatus = Math.random() > 0.5 ? 'ON' : 'OFF';
        
        try {
            mqttClient.publish(alarmTopic, alarmStatus);
            addTestResult(`发送警报${alarmNum}状态: ${alarmStatus}`, 'success');
            addTestResult(`主题: ${alarmTopic}`, 'info');
        } catch (error) {
            addTestResult(`发送失败: ${error.message}`, 'error');
        }
        
        addTestResult('=== 发送测试完成 ===', 'info');
    }, 500);
}

/**
 * 测试输入框显示
 */
function testInputDisplay() {
    addTestResult('=== 开始显示测试 ===', 'info');
    
    // 检查输入框
    const inputs = [
        { id: 'mqtt-host', name: '服务器' },
        { id: 'mqtt-port', name: '端口' },
        { id: 'mqtt-username', name: '用户名' },
        { id: 'mqtt-password', name: '密码' }
    ];
    
    let allOk = true;
    
    inputs.forEach(input => {
        const element = document.getElementById(input.id);
        if (!element) {
            addTestResult(`${input.name}输入框未找到`, 'error');
            allOk = false;
            return;
        }
        
        const value = element.value || '(空)';
        const computedStyle = window.getComputedStyle(element);
        const fontFamily = computedStyle.fontFamily;
        
        addTestResult(`${input.name}: ${value}`, 'info');
        
        // 检查端口号显示
        if (input.id === 'mqtt-port') {
            const portValue = element.value;
            if (portValue.includes('€') || portValue.includes('¥')) {
                addTestResult(`端口显示异常: ${portValue}`, 'error');
                addTestResult('检测到货币符号,字体配置可能有问题', 'warning');
                allOk = false;
            } else if (/^\d+$/.test(portValue)) {
                addTestResult('端口显示正常', 'success');
            } else {
                addTestResult(`端口格式异常: ${portValue}`, 'warning');
            }
            
            addTestResult(`字体: ${fontFamily}`, 'info');
        }
    });
    
    // 测试数字输入
    const portInput = document.getElementById('mqtt-port');
    if (portInput) {
        addTestResult('测试常用端口号显示:', 'info');
        const testPorts = [8083, 1883, 9001, 8080];
        const originalValue = portInput.value;
        
        let testIndex = 0;
        const testInterval = setInterval(() => {
            if (testIndex < testPorts.length) {
                const testPort = testPorts[testIndex];
                portInput.value = testPort;
                const displayed = portInput.value;
                
                if (displayed == testPort) {
                    addTestResult(`端口 ${testPort} 显示正常`, 'success');
                } else {
                    addTestResult(`端口 ${testPort} 显示为 ${displayed}`, 'error');
                    allOk = false;
                }
                testIndex++;
            } else {
                clearInterval(testInterval);
                portInput.value = originalValue;
                addTestResult('已恢复原始端口值', 'info');
                
                if (allOk) {
                    addTestResult('所有显示测试通过', 'success');
        } else {
                    addTestResult('部分测试未通过,请检查字体配置', 'warning');
                }
                
                addTestResult('=== 显示测试完成 ===', 'info');
            }
        }, 300);
    }
}

/**
 * 清除测试结果
 */
function clearTestResults() {
    const resultsDiv = document.getElementById('test-results');
    if (resultsDiv) {
        resultsDiv.innerHTML = '';
        addTestResult('测试结果已清空', 'success');
        }
    }

    /**
 * 发送自定义消息
 * 从输入框读取主题和消息内容并发送
 */
function sendCustomMessage() {
    addTestResult('=== 开始发送自定义消息 ===', 'info');
    
    // 获取输入框的值
    const topicInput = document.getElementById('custom-topic');
    const messageInput = document.getElementById('custom-message');
    
    if (!topicInput || !messageInput) {
        addTestResult('输入框元素未找到', 'error');
        return;
    }
    
    const topic = topicInput.value.trim();
    const message = messageInput.value.trim();
    
    // 验证输入
    if (!topic) {
        addTestResult('主题不能为空', 'error');
        topicInput.focus();
        return;
    }
    
    if (!message) {
        addTestResult('消息内容不能为空', 'error');
        messageInput.focus();
        return;
    }
    
    // 检查系统和连接状态
    if (!window.fireAlarmSystem) {
        addTestResult('系统未初始化', 'error');
        return;
    }
    
    const mqttClient = window.mqttClientManager;
    if (!mqttClient) {
        addTestResult('MQTT客户端未创建', 'error');
        return;
    }
    
    if (!mqttClient.isConnected) {
        addTestResult('MQTT未连接，请先连接MQTT服务器', 'error');
        addTestResult('提示: 点击左上角"连接"按钮建立连接', 'warning');
        return;
    }
    
    // 尝试发送消息
    try {
        addTestResult(`准备发送到主题: ${topic}`, 'info');
        addTestResult(`消息内容: ${message}`, 'info');
        
        // 发送消息
        mqttClient.publish(topic, message);
        
        addTestResult('✓ 消息发送成功！', 'success');
        addTestResult(`时间: ${new Date().toLocaleString('zh-CN')}`, 'info');
        
        // 检查消息格式
        if (message.startsWith('{') && message.endsWith('}')) {
            try {
                const jsonObj = JSON.parse(message);
                addTestResult('消息格式: JSON (已验证)', 'success');
                addTestResult(`JSON内容: ${JSON.stringify(jsonObj, null, 2)}`, 'info');
            } catch (e) {
                addTestResult('消息格式: JSON (格式可能有误)', 'warning');
                }
            } else {
            addTestResult(`消息格式: 文本 (长度: ${message.length} 字符)`, 'info');
        }
        
        // 显示发送统计
        addTestResult(`主题长度: ${topic.length} 字符`, 'info');
        addTestResult(`消息大小: ${new Blob([message]).size} 字节`, 'info');
        
    } catch (error) {
        addTestResult(`✗ 发送失败: ${error.message}`, 'error');
        console.error('Send custom message error:', error);
    }
    
    addTestResult('=== 自定义消息发送完成 ===', 'info');
}

/**
 * 快速设置常用主题
 * @param {string} topic - 预设主题
 */
function setQuickTopic(topic) {
    const topicInput = document.getElementById('custom-topic');
    if (topicInput) {
        topicInput.value = topic;
        topicInput.focus();
        addTestResult(`已设置主题: ${topic}`, 'info');
    }
}

/**
 * 快速设置常用消息
 * @param {string} message - 预设消息
 */
function setQuickMessage(message) {
    const messageInput = document.getElementById('custom-message');
    if (messageInput) {
        messageInput.value = message;
        messageInput.focus();
        addTestResult(`已设置消息: ${message}`, 'info');
    }
}

// 为输入框添加回车键发送功能
document.addEventListener('DOMContentLoaded', () => {
    const messageInput = document.getElementById('custom-message');
    if (messageInput) {
        messageInput.addEventListener('keypress', (event) => {
            if (event.key === 'Enter' && !event.shiftKey) {
                event.preventDefault();
                sendCustomMessage();
            }
        });
    }
});
