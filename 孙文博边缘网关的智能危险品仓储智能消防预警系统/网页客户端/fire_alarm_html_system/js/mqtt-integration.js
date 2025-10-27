/**
 * MQTT集成模块
 * 连接MQTT客户端与UI界面，实现数据绑定和交互
 */

class MQTTIntegration {
    constructor() {
        this.mqttClient = null;
        this.temperatureHistory = [];
        this.humidityHistory = [];
        this.tvocHistory = [];
        this.maxHistorySize = 50;
        
        // 警报状态
        this.alarmLevels = {
            temperature: 0,  // 0: 正常, 1: 警告, 2: 警报
            humidity: 0,
            tvoc: 0
        };
        
        // 趋势指示器
        this.lastValues = {
            temperature: null,
            humidity: null,
            tvoc: null
        };
        
        this.init();
    }
    
    init() {
        // 等待MQTT客户端初始化
        if (window.mqttClient) {
            this.mqttClient = window.mqttClient;
            this.setupMQTTCallbacks();
            this.setupUI();
            console.log('MQTT集成模块已初始化');
        } else {
            setTimeout(() => this.init(), 100);
        }
    }
    
    /**
     * 设置MQTT回调函数
     */
    setupMQTTCallbacks() {
        console.log('🔧 开始注册MQTT回调函数...');
        
        // 连接成功回调
        this.mqttClient.on('onConnected', () => {
            this.onMQTTConnected();
        });
        
        // 断开连接回调
        this.mqttClient.on('onDisconnected', () => {
            this.onMQTTDisconnected();
        });
        
        // 传感器数据回调
        this.mqttClient.on('onSensorDataReceived', (data) => {
            this.onSensorDataReceived(data);
        });
        
        // 消息接收回调
        this.mqttClient.on('onMessageReceived', ({ topic, message }) => {
            this.onMessageReceived(topic, message);
        });
        
        // 控制命令回调（新增）
        this.mqttClient.on('onCommandReceived', (commands) => {
            console.log('📥 onCommandReceived 回调被触发!', commands);
            this.onCommandReceived(commands);
        });
        
        // 连接错误回调
        this.mqttClient.on('onConnectionError', (error) => {
            this.onConnectionError(error);
        });
        
        console.log('✅ MQTT回调函数注册完成!');
    }
    
    /**
     * 设置UI界面
     */
    setupUI() {
        // 在图形显示界面添加MQTT连接控制面板
        this.createMQTTControlPanel();
        
        // 在数据显示界面添加实时数据显示
        this.createRealTimeDataDisplay();
        
        // 添加温湿度大字体显示到监控面板
        this.enhanceMonitorPanels();
    }
    
    /**
     * 创建MQTT控制面板
     */
    createMQTTControlPanel() {
        const graphicsView = document.getElementById('graphics-view');
        if (!graphicsView) return;
        
        const mqttPanel = document.createElement('div');
        mqttPanel.className = 'mqtt-control-panel';
        mqttPanel.innerHTML = `
            <div class="mqtt-panel-header">
                <h3>🌐 MQTT连接控制</h3>
                <span id="mqtt-status-indicator" class="status-indicator disconnected">未连接</span>
            </div>
            <div class="mqtt-panel-content">
                <div class="mqtt-config">
                    <div class="config-row">
                        <label>服务器:</label>
                        <input type="text" id="mqtt-host" value="broker.emqx.io" placeholder="MQTT服务器地址">
                    </div>
                    <div class="config-row">
                        <label>端口:</label>
                        <input type="number" id="mqtt-port" value="8083" placeholder="端口">
                    </div>
                    <div class="config-row">
                        <label>用户名:</label>
                        <input type="text" id="mqtt-username" placeholder="可选">
                    </div>
                    <div class="config-row">
                        <label>密码:</label>
                        <input type="password" id="mqtt-password" placeholder="可选">
                    </div>
                </div>
                <div class="mqtt-actions">
                    <button id="mqtt-connect-btn" class="mqtt-btn connect-btn">连接</button>
                    <button id="mqtt-disconnect-btn" class="mqtt-btn disconnect-btn" disabled>断开</button>
                    <button id="mqtt-test-btn" class="mqtt-btn test-btn" disabled>发送测试数据</button>
                </div>
                <div class="mqtt-messages">
                    <div class="messages-header">
                        <span>消息日志</span>
                        <button id="mqtt-clear-btn" class="clear-btn">清空</button>
                    </div>
                    <div id="mqtt-message-log" class="message-log"></div>
                </div>
            </div>
        `;
        
        // 插入到图形显示界面的开头
        graphicsView.insertBefore(mqttPanel, graphicsView.firstChild);
        
        // 绑定事件
        this.bindMQTTPanelEvents();
    }
    
    /**
     * 绑定MQTT面板事件
     */
    bindMQTTPanelEvents() {
        const connectBtn = document.getElementById('mqtt-connect-btn');
        const disconnectBtn = document.getElementById('mqtt-disconnect-btn');
        const testBtn = document.getElementById('mqtt-test-btn');
        const clearBtn = document.getElementById('mqtt-clear-btn');
        
        if (connectBtn) {
            connectBtn.addEventListener('click', () => this.connectMQTT());
        }
        
        if (disconnectBtn) {
            disconnectBtn.addEventListener('click', () => this.disconnectMQTT());
        }
        
        if (testBtn) {
            testBtn.addEventListener('click', () => this.sendTestData());
        }
        
        if (clearBtn) {
            clearBtn.addEventListener('click', () => this.clearMessageLog());
        }
    }
    
    /**
     * 连接MQTT
     */
    connectMQTT() {
        const host = document.getElementById('mqtt-host').value;
        const port = document.getElementById('mqtt-port').value;
        const username = document.getElementById('mqtt-username').value;
        const password = document.getElementById('mqtt-password').value;
        
        if (!host) {
            this.showNotification('请输入服务器地址', 'error');
            return;
        }
        
        this.addMessageToLog('正在连接到 ' + host + ':' + port + '...', 'auto');
        
        this.mqttClient.connect({
            host,
            port: parseInt(port),
            username,
            password
        });
    }
    
    /**
     * 断开MQTT连接
     */
    disconnectMQTT() {
        this.mqttClient.disconnect();
    }
    
    /**
     * 发送测试数据
     */
    sendTestData() {
        this.mqttClient.sendTestData();
        this.addMessageToLog('✓ 已发送测试数据', 'auto');
    }
    
    /**
     * MQTT连接成功
     */
    onMQTTConnected() {
        console.log('✓ MQTT连接成功回调');
        
        // 更新UI状态
        const statusIndicator = document.getElementById('mqtt-status-indicator');
        if (statusIndicator) {
            statusIndicator.textContent = '已连接';
            statusIndicator.className = 'status-indicator connected';
        }
        
        // 更新按钮状态
        const connectBtn = document.getElementById('mqtt-connect-btn');
        const disconnectBtn = document.getElementById('mqtt-disconnect-btn');
        const testBtn = document.getElementById('mqtt-test-btn');
        
        if (connectBtn) connectBtn.disabled = true;
        if (disconnectBtn) disconnectBtn.disabled = false;
        if (testBtn) testBtn.disabled = false;
        
        this.addMessageToLog('✓ MQTT连接成功！', 'auto');
        this.showNotification('MQTT连接成功！', 'success');
    }
    
    /**
     * MQTT断开连接
     */
    onMQTTDisconnected() {
        console.log('MQTT断开连接回调');
        
        // 更新UI状态
        const statusIndicator = document.getElementById('mqtt-status-indicator');
        if (statusIndicator) {
            statusIndicator.textContent = '未连接';
            statusIndicator.className = 'status-indicator disconnected';
        }
        
        // 更新按钮状态
        const connectBtn = document.getElementById('mqtt-connect-btn');
        const disconnectBtn = document.getElementById('mqtt-disconnect-btn');
        const testBtn = document.getElementById('mqtt-test-btn');
        
        if (connectBtn) connectBtn.disabled = false;
        if (disconnectBtn) disconnectBtn.disabled = true;
        if (testBtn) testBtn.disabled = true;
        
        this.addMessageToLog('✗ MQTT连接已断开', 'auto');
    }
    
    /**
     * 接收到传感器数据
     */
    onSensorDataReceived(data) {
        console.log('收到传感器数据:', data);
        
        // 提取温湿度和TVOC数据
        let temperature = data.temp || data.temperature;
        let humidity = data.hum || data.humidity;
        let tvoc = data.TVOC || 0;
        
        if (temperature !== undefined && humidity !== undefined) {
            // 更新历史数据
            this.updateHistory(temperature, humidity, tvoc);
            
            // 更新显示
            this.updateTemperatureDisplay(temperature);
            this.updateHumidityDisplay(humidity);
            this.updateTvocDisplay(tvoc);
            
            // 更新图表（如果在数据显示界面）
            if (window.chartMonitor && window.fireAlarmSystem.currentView === 'data') {
                this.updateChartWithMQTTData(temperature, humidity, tvoc);
            }
            
            // 检查警报条件
            this.checkAlarmConditions(temperature, humidity, tvoc);
            
            // 添加到消息日志
            this.addMessageToLog(
                `📊 传感器数据 - 温度: ${temperature.toFixed(1)}°C, 湿度: ${humidity.toFixed(1)}%, TVOC: ${tvoc.toFixed(1)} mg/m³`,
                'auto'
            );
        }
    }
    
    /**
     * 更新历史数据
     */
    updateHistory(temperature, humidity, tvoc) {
        this.temperatureHistory.push(temperature);
        this.humidityHistory.push(humidity);
        this.tvocHistory.push(tvoc);
        
        // 限制历史数据大小
        if (this.temperatureHistory.length > this.maxHistorySize) {
            this.temperatureHistory.shift();
            this.humidityHistory.shift();
            this.tvocHistory.shift();
        }
    }
    
    /**
     * 更新温度显示
     */
    updateTemperatureDisplay(temperature) {
        const tempDisplay = document.getElementById('temp-display');
        if (!tempDisplay) return;
        
        const tempValue = tempDisplay.querySelector('.temp-value');
        const statusText = tempDisplay.querySelector('p');
        
        if (tempValue) {
            tempValue.textContent = `${temperature.toFixed(1)}°C`;
            
            // 添加趋势指示器
            const trend = this.getTrend('temperature', temperature);
            const trendIcon = trend === 'up' ? '↑' : trend === 'down' ? '↓' : '→';
            tempValue.innerHTML = `${temperature.toFixed(1)}°C <span class="trend-indicator ${trend}">${trendIcon}</span>`;
        }
        
        // 更新状态文本和样式
        tempDisplay.classList.remove('alarm-active', 'warning-active', 'normal-active');
        
        if (temperature > 80) {
            tempDisplay.classList.add('alarm-active');
            if (statusText) statusText.textContent = '⚠️ 温度过高！';
            this.alarmLevels.temperature = 2;
        } else if (temperature > 60) {
            tempDisplay.classList.add('warning-active');
            if (statusText) statusText.textContent = '⚡ 温度偏高';
            this.alarmLevels.temperature = 1;
        } else {
            tempDisplay.classList.add('normal-active');
            if (statusText) statusText.textContent = '✓ 温度正常';
            this.alarmLevels.temperature = 0;
        }
    }
    
    /**
     * 更新湿度显示
     */
    updateHumidityDisplay(humidity) {
        // 可以添加一个湿度显示面板
        console.log('湿度:', humidity);
    }
    
    /**
     * 更新TVOC显示
     */
    updateTvocDisplay(tvoc) {
        if (tvoc > 100) {
            this.triggerTvocAlarm(tvoc);
        }
    }
    
    /**
     * 触发TVOC警报
     */
    triggerTvocAlarm(tvoc) {
        let level = 1;
        let message = '';
        
        if (tvoc > 300) {
            level = 3;
            message = '🚨🚨🚨 三级警报！严重TVOC超标！';
        } else if (tvoc > 200) {
            level = 2;
            message = '🚨🚨 二级警报！TVOC浓度过高！';
        } else {
            level = 1;
            message = '🚨 一级警报！检测到TVOC超标！';
        }
        
        this.addMessageToLog(message, 'auto');
        this.showAlarmNotification(message, level);
    }
    
    /**
     * 获取数据趋势
     */
    getTrend(type, currentValue) {
        const lastValue = this.lastValues[type];
        this.lastValues[type] = currentValue;
        
        if (lastValue === null) return 'stable';
        
        const diff = currentValue - lastValue;
        if (Math.abs(diff) < 0.5) return 'stable';
        return diff > 0 ? 'up' : 'down';
    }
    
    /**
     * 检查警报条件
     */
    checkAlarmConditions(temperature, humidity, tvoc) {
        let maxLevel = 0;
        
        // 温度警报
        if (temperature > 80) maxLevel = Math.max(maxLevel, 3);
        else if (temperature > 60) maxLevel = Math.max(maxLevel, 2);
        else if (temperature > 45) maxLevel = Math.max(maxLevel, 1);
        
        // 湿度警报
        if (humidity > 90 || humidity < 10) maxLevel = Math.max(maxLevel, 2);
        
        // TVOC警报
        if (tvoc > 300) maxLevel = Math.max(maxLevel, 3);
        else if (tvoc > 200) maxLevel = Math.max(maxLevel, 2);
        else if (tvoc > 100) maxLevel = Math.max(maxLevel, 1);
        
        // 更新系统警报级别
        if (window.fireAlarmSystem && maxLevel > 0) {
            window.fireAlarmSystem.updateSystemStatus({
                temperature: temperature,
                alarmLevel: maxLevel
            });
        }
    }
    
    /**
     * 使用MQTT数据更新图表
     */
    updateChartWithMQTTData(temperature, humidity, tvoc) {
        if (!window.chartMonitor) return;
        
        // 获取当前时间
        const currentTime = (Date.now() - window.chartMonitor.startTime) / 1000;
        
        // 更新图表数据
        window.chartMonitor.sensorData.temperature.values.push(temperature);
        window.chartMonitor.sensorData.humidity.values.push(humidity);
        window.chartMonitor.sensorData.tvoc.values.push(tvoc);
        window.chartMonitor.timeLabels.push(currentTime.toFixed(1) + 's');
        
        // 限制数据点数量
        if (window.chartMonitor.sensorData.temperature.values.length > window.chartMonitor.maxDataPoints) {
            Object.keys(window.chartMonitor.sensorData).forEach(key => {
                window.chartMonitor.sensorData[key].values.shift();
            });
            window.chartMonitor.timeLabels.shift();
        }
        
        // 更新图表
        window.chartMonitor.updateChart();
    }
    
    /**
     * 接收到MQTT消息
     */
    onMessageReceived(topic, message) {
        console.log(`📥 收到消息 - ${topic}:`, message);
        
        // 添加到消息日志
        this.addMessageToLog(`📥 主题: ${topic}\n内容: ${message}`, 'auto');
    }
    
    /**
     * 连接错误
     */
    onConnectionError(error) {
        console.error('MQTT连接错误:', error);
        this.addMessageToLog(`❌ 连接错误: ${error}`, 'auto');
        this.showNotification(`连接错误: ${error}`, 'error');
    }
    
    /**
     * 添加消息到日志（增强版 - 基于Qt逻辑）
     */
    addMessageToLog(message, type = 'auto') {
        const messageLog = document.getElementById('mqtt-message-log');
        if (!messageLog) return;
        
        // 获取当前时间戳
        const timestamp = new Date().toLocaleTimeString('zh-CN', { 
            hour12: false, 
            hour: '2-digit', 
            minute: '2-digit', 
            second: '2-digit' 
        });
        
        // 如果消息已经包含时间戳，直接使用
        let formattedMessage = message;
        if (!message.startsWith('[')) {
            formattedMessage = `${message}`;
        }
        
        // 自动检测消息类型（基于Qt的颜色分类逻辑）
        let messageType = type;
        let messageClass = '';
        
        if (type === 'auto') {
            // 成功消息 - 绿色
            if (formattedMessage.includes('✓') || 
                formattedMessage.includes('连接成功') || 
                formattedMessage.includes('成功')) {
                messageType = 'success';
                messageClass = 'msg-success';
            }
            // 错误消息 - 红色
            else if (formattedMessage.includes('✗') || 
                     formattedMessage.includes('❌') || 
                     formattedMessage.includes('错误') ||
                     formattedMessage.includes('失败')) {
                messageType = 'error';
                messageClass = 'msg-error';
            }
            // 接收消息 - 蓝色
            else if (formattedMessage.includes('📥') || 
                     formattedMessage.includes('收到')) {
                messageType = 'info';
                messageClass = 'msg-receive';
            }
            // 发送消息 - 橙色
            else if (formattedMessage.includes('📤') || 
                     formattedMessage.includes('发送')) {
                messageType = 'warning';
                messageClass = 'msg-send';
            }
            // 传感器数据 - 青色
            else if (formattedMessage.includes('📊') || 
                     formattedMessage.includes('传感器') ||
                     formattedMessage.includes('温度') ||
                     formattedMessage.includes('湿度')) {
                messageType = 'data';
                messageClass = 'msg-sensor';
            }
            // 警报和命令 - 黄色/红色闪烁
            else if (formattedMessage.includes('🚨') || 
                     formattedMessage.includes('🎛️') ||
                     formattedMessage.includes('警报') ||
                     formattedMessage.includes('烟雾')) {
                messageType = 'alarm';
                messageClass = 'msg-alarm';
            }
            // 普通消息 - 默认
            else {
                messageType = 'info';
                messageClass = 'msg-normal';
            }
        } else {
            // 使用指定的类型
            switch(type) {
                case 'success':
                    messageClass = 'msg-success';
                    break;
                case 'error':
                    messageClass = 'msg-error';
                    break;
                case 'warning':
                    messageClass = 'msg-send';
                    break;
                case 'data':
                    messageClass = 'msg-sensor';
                    break;
                case 'alarm':
                    messageClass = 'msg-alarm';
                    break;
                default:
                    messageClass = 'msg-normal';
            }
        }
        
        // 创建消息元素
        const messageDiv = document.createElement('div');
        messageDiv.className = `log-message ${messageType} ${messageClass}`;
        messageDiv.innerHTML = `<span class="timestamp">[${timestamp}]</span> <span class="msg-content">${formattedMessage}</span>`;
        
        // 添加到日志
        messageLog.appendChild(messageDiv);
        
        // 自动滚动到底部
        messageLog.scrollTop = messageLog.scrollHeight;
        
        // 限制日志数量（保持最新的100条）
        while (messageLog.children.length > 100) {
            messageLog.removeChild(messageLog.firstChild);
        }
    }
    
    /**
     * 添加发送消息到日志（对应Qt的发送消息显示）
     */
    addSendMessageToLog(topic, message) {
        const timestamp = new Date().toLocaleTimeString('zh-CN', { 
            hour12: false, 
            hour: '2-digit', 
            minute: '2-digit', 
            second: '2-digit' 
        });
        const formattedMsg = `📤 发送到主题 '${topic}': ${message}`;
        this.addMessageToLog(formattedMsg, 'auto');
    }
    
    /**
     * 添加接收消息到日志（对应Qt的接收消息显示）
     */
    addReceiveMessageToLog(topic, message) {
        const timestamp = new Date().toLocaleTimeString('zh-CN', { 
            hour12: false, 
            hour: '2-digit', 
            minute: '2-digit', 
            second: '2-digit' 
        });
        const formattedMsg = `📥 来自主题 '${topic}': ${message}`;
        this.addMessageToLog(formattedMsg, 'auto');
    }
    
    /**
     * 清空消息日志
     */
    clearMessageLog() {
        const messageLog = document.getElementById('mqtt-message-log');
        if (messageLog) {
            messageLog.innerHTML = '';
        }
        this.mqttClient.clearHistory();
    }
    
    /**
     * 显示通知
     */
    showNotification(message, type = 'info') {
        if (window.fireAlarmSystem) {
            window.fireAlarmSystem.showNotification(message, type);
        }
    }
    
    /**
     * 显示警报通知
     */
    showAlarmNotification(message, level) {
        const notification = document.createElement('div');
        notification.className = `alarm-notification level-${level}`;
        notification.innerHTML = `
            <div class="alarm-content">
                <div class="alarm-icon">🚨</div>
                <div class="alarm-text">${message}</div>
                <button class="alarm-close">×</button>
            </div>
        `;
        
        document.body.appendChild(notification);
        
        // 添加关闭按钮事件
        const closeBtn = notification.querySelector('.alarm-close');
        closeBtn.addEventListener('click', () => {
            notification.remove();
        });
        
        // 自动关闭
        setTimeout(() => {
            if (notification.parentNode) {
                notification.remove();
            }
        }, 5000);
        
        // 播放警报声音
        if (level >= 2) {
            this.playAlarmSound();
        }
    }
    
    /**
     * 播放警报声音
     */
    playAlarmSound() {
        // 使用Web Audio API播放警报声
        if (window.controlPanel) {
            window.controlPanel.playAlertSound('alarm');
        }
    }
    
    /**
     * 创建实时数据显示
     */
    createRealTimeDataDisplay() {
        // 在数据显示界面添加实时数据信息
        const dataView = document.getElementById('data-view');
        if (!dataView) return;
        
        const infoPanel = document.createElement('div');
        infoPanel.className = 'realtime-info-panel';
        infoPanel.innerHTML = `
            <div class="info-header">📊 实时MQTT数据流</div>
            <div class="info-stats">
                <div class="stat-item">
                    <span class="stat-label">接收数据:</span>
                    <span id="mqtt-data-count" class="stat-value">0</span>
                </div>
                <div class="stat-item">
                    <span class="stat-label">最后更新:</span>
                    <span id="mqtt-last-update" class="stat-value">--:--:--</span>
                </div>
            </div>
        `;
        
        const monitoringHeader = dataView.querySelector('.monitoring-header');
        if (monitoringHeader) {
            monitoringHeader.after(infoPanel);
        }
    }
    
    /**
     * 增强监控面板
     */
    enhanceMonitorPanels() {
        // 为监控显示器添加更多功能
        const alarmDisplays = document.querySelectorAll('[id^="alarm-display-"]');
        alarmDisplays.forEach((display, index) => {
            // 添加实时时间显示
            const timeDiv = document.createElement('div');
            timeDiv.className = 'display-time';
            timeDiv.textContent = new Date().toLocaleTimeString();
            display.appendChild(timeDiv);
            
            // 定时更新时间
            setInterval(() => {
                timeDiv.textContent = new Date().toLocaleTimeString();
            }, 1000);
        });
    }
    
    /**
     * 处理接收到的控制命令（开关同步）
     * @param {Object} commands - 命令对象，键为命令名，值为命令值（true/false或1/0）
     */
    onCommandReceived(commands) {
        console.log('🎛️ 收到控制命令，开始同步开关:', commands);
        
        // 定义命令到开关ID的映射
        const commandToSwitchMap = {
            'open_alarm_light': 'switch-1',           // 一级: 打开警报灯
            'upload_alarm': 'switch-2',               // 一级: 上传警报
            'close_ventilation': 'switch-3',          // 二级: 关闭通风
            'close_pipeline': 'switch-4',             // 二级: 关闭输送管道
            'open_secondary_alarm': 'switch-5',       // 二级: 二级响应报警
            'open_fire_extinguisher': 'switch-6',     // 二级: 开启灭火器
            'open_tertiary_alarm': 'switch-7',        // 三级: 打开三级报警器
            'open_tertiary_light': 'switch-8',        // 三级: 打开三级报警灯
            'open_alarm_vibration': 'switch-9',       // 三级: 打开警报震动
            'increase_fire_extinguisher': 'switch-10' // 三级: 加大灭火器
        };
        
        // 命令的中文名称映射
        const commandNameMap = {
            'open_alarm_light': '打开警报灯',
            'upload_alarm': '上传警报',
            'close_ventilation': '关闭通风',
            'close_pipeline': '关闭输送管道',
            'open_secondary_alarm': '二级响应报警',
            'open_fire_extinguisher': '开启灭火器',
            'open_tertiary_alarm': '打开三级报警器',
            'open_tertiary_light': '打开三级报警灯',
            'open_alarm_vibration': '打开警报震动',
            'increase_fire_extinguisher': '加大灭火器'
        };
        
        // 遍历所有命令并同步开关
        for (const [command, value] of Object.entries(commands)) {
            const switchId = commandToSwitchMap[command];
            
            if (switchId) {
                const switchElement = document.getElementById(switchId);
                const commandName = commandNameMap[command] || command;
                
                if (switchElement) {
                    // 将值转换为布尔值（支持 true/false 和 1/0）
                    const boolValue = (value === true || value === 1 || value === '1' || value === 'true');
                    
                    // 更新开关状态
                    const oldState = switchElement.checked;
                    switchElement.checked = boolValue;
                    
                    // 🔧 手动触发change事件，以便更新底色和其他UI效果
                    const changeEvent = new Event('change', { bubbles: true });
                    switchElement.dispatchEvent(changeEvent);
                    
                    // 如果状态发生变化，显示浮窗提示
                    if (oldState !== boolValue) {
                        const statusText = boolValue ? '已打开' : '已关闭';
                        const statusColor = boolValue ? '#4CAF50' : '#ff9800';
                        
                        this.showToast(`🎛️ ${commandName} ${statusText}`, statusColor);
                        
                        // 添加到消息日志
                        this.addMessageToLog(
                            `🎛️ 命令同步: ${commandName} → ${statusText}`,
                            'auto'
                        );
                        
                        console.log(`✓ 开关 ${switchId} 已同步: ${commandName} = ${boolValue}`);
                    }
                } else {
                    console.warn(`⚠️ 未找到开关元素: ${switchId}`);
                }
            } else {
                console.log(`ℹ️ 未映射的命令: ${command}`);
            }
        }
    }
    
    /**
     * 显示浮窗提示（Toast通知）
     * @param {string} message - 提示消息
     * @param {string} bgColor - 背景颜色（可选）
     */
    showToast(message, bgColor = '#333') {
        // 创建toast容器（如果不存在）
        let toastContainer = document.getElementById('toast-container');
        if (!toastContainer) {
            toastContainer = document.createElement('div');
            toastContainer.id = 'toast-container';
            toastContainer.style.cssText = `
                position: fixed;
                top: 20px;
                right: 20px;
                z-index: 10000;
                display: flex;
                flex-direction: column;
                gap: 10px;
            `;
            document.body.appendChild(toastContainer);
        }
        
        // 创建toast元素
        const toast = document.createElement('div');
        toast.className = 'toast-notification';
        toast.style.cssText = `
            background-color: ${bgColor};
            color: white;
            padding: 15px 25px;
            border-radius: 8px;
            box-shadow: 0 4px 12px rgba(0, 0, 0, 0.3);
            font-size: 14px;
            font-weight: 500;
            min-width: 250px;
            max-width: 400px;
            animation: slideIn 0.3s ease-out, fadeOut 0.3s ease-in 2.7s;
            display: flex;
            align-items: center;
            gap: 10px;
            opacity: 0.95;
        `;
        toast.textContent = message;
        
        // 添加关闭按钮
        const closeBtn = document.createElement('span');
        closeBtn.innerHTML = '×';
        closeBtn.style.cssText = `
            margin-left: auto;
            cursor: pointer;
            font-size: 20px;
            font-weight: bold;
            opacity: 0.7;
            transition: opacity 0.2s;
        `;
        closeBtn.onmouseover = () => closeBtn.style.opacity = '1';
        closeBtn.onmouseout = () => closeBtn.style.opacity = '0.7';
        closeBtn.onclick = () => toast.remove();
        toast.appendChild(closeBtn);
        
        // 添加动画样式（如果还没有）
        if (!document.getElementById('toast-animations')) {
            const style = document.createElement('style');
            style.id = 'toast-animations';
            style.textContent = `
                @keyframes slideIn {
                    from {
                        transform: translateX(400px);
                        opacity: 0;
                    }
                    to {
                        transform: translateX(0);
                        opacity: 0.95;
                    }
                }
                @keyframes fadeOut {
                    from {
                        opacity: 0.95;
                    }
                    to {
                        opacity: 0;
                    }
                }
            `;
            document.head.appendChild(style);
        }
        
        // 添加到容器
        toastContainer.appendChild(toast);
        
        // 3秒后自动移除
        setTimeout(() => {
            toast.remove();
        }, 3000);
    }
}

// 页面加载完成后初始化MQTT集成
document.addEventListener('DOMContentLoaded', () => {
    window.mqttIntegration = new MQTTIntegration();
    console.log('MQTT集成模块已就绪');
});

