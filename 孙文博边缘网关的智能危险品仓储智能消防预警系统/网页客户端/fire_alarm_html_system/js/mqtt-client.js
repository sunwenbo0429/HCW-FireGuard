/**
 * MQTT客户端模块 - 基于MQTT.js完整实现
 * 实现MQTT WebSocket连接、订阅、发布等功能
 */

class MQTTClientManager {
    constructor() {
        this.client = null;
        this.isConnected = false;
        this.host = '120.55.7.128';
        this.port = 8083;  // WebSocket端口
        this.clientId = 'WebClient_' + this.generateClientId();
        this.username = 'MQTT1';
        this.password = '123456';
        
        // 订阅的主题列表
        this.subscribedTopics = [];
        
        // 回调函数
        this.callbacks = {
            onConnected: [],
            onDisconnected: [],
            onMessageReceived: [],
            onConnectionError: [],
            onSensorDataReceived: [],
            onCommandReceived: []
        };
        
        // 消息历史
        this.messageHistory = [];
        this.maxHistorySize = 100;
        
        // 最后接收的传感器数据
        this.lastSensorData = {
            temperature: null,
            humidity: null,
            tvoc: null
        };
        
        console.log('MQTT客户端管理器已初始化');
    }
    
    /**
     * 生成唯一的客户端ID
     * 使用时间戳和随机数确保唯一性
     */
    generateClientId() {
        const timestamp = Date.now().toString(36);
        const random = Math.random().toString(36).substr(2, 9);
        const extra = Math.floor(Math.random() * 10000);
        return `${timestamp}_${random}_${extra}`;
    }
    
    /**
     * 连接到MQTT服务器
     * @param {Object} config - 连接配置
     */
    connect(config = {}) {
        // 如果已经有客户端连接，先断开
        if (this.client) {
            console.log('检测到已有连接，先断开...');
            try {
                this.client.end(true);
            } catch (e) {
                console.log('断开旧连接时出错:', e);
            }
            this.client = null;
            this.isConnected = false;
        }
        
        // 更新配置
        if (config.host) this.host = config.host;
        if (config.port) this.port = parseInt(config.port);
        if (config.username) this.username = config.username;
        if (config.password) this.password = config.password;
        
        // 重新生成客户端ID，避免冲突
        this.clientId = 'WebClient_' + this.generateClientId();
        
        try {
            // 构建WebSocket URL
            const wsUrl = `ws://${this.host}:${this.port}/mqtt`;
            
            console.log(`正在连接到MQTT服务器: ${wsUrl}`);
            console.log(`客户端ID: ${this.clientId}`);
            console.log(`用户名: ${this.username}`);
            
            // 连接选项
            const options = {
                clientId: this.clientId,
                clean: true,  // 清理会话
                connectTimeout: 4000,
                reconnectPeriod: 0  // 禁用自动重连，由用户手动控制
            };
            
            // 如果有用户名和密码，添加到选项
            if (this.username) {
                options.username = this.username;
            }
            if (this.password) {
                options.password = this.password;
            }
            
            // 使用MQTT.js连接
            this.client = mqtt.connect(wsUrl, options);
            
            // 设置事件处理器
            this.setupEventHandlers();
            
        } catch (error) {
            console.error('MQTT连接失败:', error);
            this.triggerCallback('onConnectionError', error.message);
        }
    }
    
    /**
     * 设置MQTT事件处理器
     */
    setupEventHandlers() {
        if (!this.client) return;
        
        // 连接成功
        this.client.on('connect', () => {
            this.isConnected = true;
            console.log('✓ MQTT连接成功！');
            this.triggerCallback('onConnected');
            
            // 自动订阅默认主题
            this.autoSubscribeDefaultTopics();
        });
        
        // 连接断开
        this.client.on('disconnect', () => {
            this.isConnected = false;
            console.log('MQTT连接已断开');
            this.triggerCallback('onDisconnected');
        });
        
        // 连接错误
        this.client.on('error', (error) => {
            console.error('MQTT错误:', error);
            this.triggerCallback('onConnectionError', error.message);
        });
        
        // 接收到消息
        this.client.on('message', (topic, message) => {
            const messageStr = message.toString();
            this.handleMessage(topic, messageStr);
        });
        
        // 重连中
        this.client.on('reconnect', () => {
            console.log('正在重新连接MQTT服务器...');
        });
        
        // 连接关闭
        this.client.on('close', () => {
            this.isConnected = false;
            console.log('MQTT连接已关闭');
        });
        
        // 离线
        this.client.on('offline', () => {
            console.log('MQTT客户端离线');
        });
    }
    
    /**
     * 自动订阅默认主题
     */
    autoSubscribeDefaultTopics() {
        const defaultTopics = [
            // 测试主题
            'test1',
            'test2',
            'linux',
            
            // 传感器数据主题
            'home/sensor/data',
            'fire_alarm/temperature',
            'fire_alarm/humidity',
            'fire_alarm/smoke',
            
            // 一级响应控制主题
            'fire_alarm/level1/alarm_light',
            'fire_alarm/level1/upload',
            
            // 二级响应控制主题
            'fire_alarm/level2/ventilation',
            'fire_alarm/level2/pipeline',
            'fire_alarm/level2/alarm',
            'fire_alarm/level2/extinguisher',
            
            // 三级响应控制主题
            'fire_alarm/level3/alarm',
            'fire_alarm/level3/light',
            'fire_alarm/level3/vibration',
            'fire_alarm/level3/extinguisher_increase',
            
            // 警报反馈主题
            'fire_alarm/alarm1',
            'fire_alarm/alarm2',
            'fire_alarm/alarm3',
            
            // ✅ 新增四个警报主题（用于触发弹窗）
            'home/alarm/gas_leak',      // 气体泄漏警报
            'home/alarm/temperature',   // 温度警报
            'home/alarm/humidity',      // 湿度警报
            'home/alarm/smoke',         // 烟雾警报
            
            // 控制状态反馈
            'home/control/status',
            'home/control/feedback',
            
            // 控制命令主题（用于接收开关同步命令）
            'home/control/command'
        ];
        
        defaultTopics.forEach(topic => {
            this.subscribe(topic);
        });
        
        console.log(`✓ 已订阅 ${defaultTopics.length} 个MQTT主题`);
    }
    
    /**
     * 断开MQTT连接
     */
    disconnect() {
        if (!this.client || !this.isConnected) {
            console.log('MQTT未连接');
            return;
        }
        
        this.client.end(true);  // 强制断开连接
        this.isConnected = false;
        this.subscribedTopics = [];
        console.log('MQTT连接已断开');
        this.triggerCallback('onDisconnected');
    }
    
    /**
     * 订阅主题
     * @param {string} topic - 主题名称
     */
    subscribe(topic) {
        if (!this.client || !this.isConnected) {
            console.warn('MQTT未连接，无法订阅主题:', topic);
            return false;
        }
        
        if (this.subscribedTopics.includes(topic)) {
            console.log('已订阅主题:', topic);
            return true;
        }
        
        this.client.subscribe(topic, (err) => {
            if (err) {
                console.error(`订阅主题 ${topic} 失败:`, err);
                return false;
            }
            
            this.subscribedTopics.push(topic);
            console.log(`✓ 已订阅主题: ${topic}`);
        });
        
        return true;
    }
    
    /**
     * 取消订阅主题
     * @param {string} topic - 主题名称
     */
    unsubscribe(topic) {
        if (!this.client || !this.isConnected) {
            return false;
        }
        
        this.client.unsubscribe(topic, (err) => {
            if (err) {
                console.error(`取消订阅主题 ${topic} 失败:`, err);
                return false;
            }
            
            const index = this.subscribedTopics.indexOf(topic);
            if (index > -1) {
                this.subscribedTopics.splice(index, 1);
                console.log(`已取消订阅主题: ${topic}`);
            }
        });
        
        return true;
    }
    
    /**
     * 发布消息
     * @param {string} topic - 主题名称
     * @param {string|Object} message - 消息内容
     */
    publish(topic, message) {
        if (!this.client || !this.isConnected) {
            console.warn('MQTT未连接，无法发布消息');
            return false;
        }
        
        // 如果是对象，转换为JSON字符串
        const messageStr = typeof message === 'object' 
            ? JSON.stringify(message) 
            : String(message);
        
        this.client.publish(topic, messageStr, (err) => {
            if (err) {
                console.error(`发布消息到主题 ${topic} 失败:`, err);
                return false;
            }
            
            console.log(`📤 已发布消息到主题 ${topic}:`, messageStr);
        });
        
        return true;
    }
    
    /**
     * 发送传感器数据
     * @param {number} temperature - 温度
     * @param {number} humidity - 湿度
     * @param {number} tvoc - TVOC浓度
     */
    sendSensorData(temperature, humidity, tvoc = 0) {
        const data = {
            temp: temperature,
            hum: humidity,
            TVOC: tvoc,
            timestamp: new Date().toISOString(),
            device_id: this.clientId
        };
        
        this.publish('home/sensor/data', data);
        console.log('✓ 已发送传感器数据:', data);
    }
    
    /**
     * 发送控制命令
     * @param {string} command - 命令名称
     * @param {boolean} value - 命令值
     */
    sendControlCommand(command, value) {
        const data = {
            [command]: value,
            timestamp: new Date().toISOString()
        };
        
        this.publish('home/control/command', data);  // 发布到home/control/command主题
        console.log('✓ 已发送控制命令:', data);
    }
    
    /**
     * 处理接收到的消息
     * @param {string} topic - 主题
     * @param {string} message - 消息内容
     */
    handleMessage(topic, message) {
        console.log(`📥 收到消息 - 主题: ${topic}, 内容:`, message);
        
        // 添加到历史记录
        this.addToHistory(topic, message);
        
        // 触发通用消息回调
        this.triggerCallback('onMessageReceived', { topic, message });
        
        // 解析消息
        this.parseMessage(topic, message);
    }
    
    /**
     * 解析消息内容
     */
    parseMessage(topic, message) {
        try {
            // 尝试解析为JSON
            const data = JSON.parse(message);
            
            // 根据主题类型处理
            // 优先检查home/control/command主题（控制命令主题）
            if (topic === 'home/control/command') {
                // 控制命令格式：{"open_alarm_light":1,"close_ventilation":0,...}
                console.log('✓ 接收到home/control/command主题数据:', data);
                
                // 处理所有控制命令（开关同步）
                this.handleControlCommandsFromSensorData(data);
                
                return;
            } else if (topic === 'home/sensor/data' || topic.includes('sensor')) {
                // 标准传感器数据格式：{"temp":xx.xx,"hum":xx.xx} 或 {"TVOC":xx,"CO2":xx}
                console.log('✓ 接收到传感器数据主题:', topic, data);
                
                // 处理传感器数据（包括temp、hum、TVOC等）
                if (data.temp !== undefined || data.hum !== undefined || data.TVOC !== undefined) {
                    this.handleSensorData(data);
                }
                
                return;
            } else if (topic === 'test1' || topic === 'linux' || topic.includes('sensor')) {
                // 兼容旧主题格式
                if (data.temp !== undefined || data.hum !== undefined || data.TVOC !== undefined) {
                    this.handleSensorData(data);
                    return;
                }
                
                // 控制命令回显
                this.handleControlCommand(data);
            } else if (topic.includes('alarm') || topic.includes('tvoc')) {
                // 警报数据
                this.handleAlarmData(data);
            } else {
                // 其他消息
                this.triggerCallback('onCommandReceived', data);
            }
        } catch (e) {
            // 不是JSON格式
            // 尝试解析文本格式的传感器数据：temp:25.5 hum:60.0 smoke:0.5
            const textData = this.parseTextData(message);
            if (textData) {
                this.handleSensorData(textData);
            } else {
                // 作为普通文本处理
                this.triggerCallback('onCommandReceived', message);
            }
        }
    }
    
    /**
     * 解析文本格式的传感器数据
     */
    parseTextData(message) {
        const data = {};
        
        // 匹配 temp:25.5 格式
        const tempMatch = message.match(/temp[:\s]+([0-9.]+)/i);
        if (tempMatch) {
            data.temp = parseFloat(tempMatch[1]);
        }
        
        // 匹配 hum:60.0 格式
        const humMatch = message.match(/hum[:\s]+([0-9.]+)/i);
        if (humMatch) {
            data.hum = parseFloat(humMatch[1]);
        }
        
        // 匹配 TVOC:100.0 格式
        const tvocMatch = message.match(/TVOC[:\s]+([0-9.]+)/i);
        if (tvocMatch) {
            data.TVOC = parseFloat(tvocMatch[1]);
        }
        
        // 如果至少有一个数据，返回
        if (Object.keys(data).length > 0) {
            return data;
        }
        
        return null;
    }
    
    /**
     * 处理传感器数据
     */
    handleSensorData(data) {
        console.log('传感器数据:', data);
        
        // 更新最后接收的数据
        if (data.temp !== undefined) {
            this.lastSensorData.temperature = data.temp;
        }
        if (data.hum !== undefined) {
            this.lastSensorData.humidity = data.hum;
        }
        if (data.TVOC !== undefined) {
            this.lastSensorData.tvoc = data.TVOC;
        }
        
        // ✅ 合并数据：如果当前消息缺少某些字段，用缓存的数据补充
        const mergedData = {
            temp: data.temp !== undefined ? data.temp : this.lastSensorData.temperature,
            hum: data.hum !== undefined ? data.hum : this.lastSensorData.humidity,
            TVOC: data.TVOC !== undefined ? data.TVOC : this.lastSensorData.tvoc
        };
        
        console.log('🔄 合并后的传感器数据:', mergedData);
        
        this.triggerCallback('onSensorDataReceived', mergedData);
    }
    
    /**
     * 处理来自传感器数据主题的控制命令
     * 从home/sensor/data主题中提取控制命令并触发回调
     */
    handleControlCommandsFromSensorData(data) {
        console.log('🔍 [步骤1] handleControlCommandsFromSensorData 被调用');
        console.log('🔍 [步骤1] 接收到的数据:', JSON.stringify(data));
        console.log('🔍 [步骤1] 数据类型:', typeof data);
        
        // 定义所有支持的控制命令列表
        const controlCommands = [
            'open_alarm_light',      // 一级: 打开警报灯
            'upload_alarm',          // 一级: 上传警报
            'close_ventilation',     // 二级: 关闭通风
            'close_pipeline',        // 二级: 关闭输送管道
            'open_secondary_alarm',  // 二级: 二级响应报警
            'open_fire_extinguisher',// 二级: 开启灭火器
            'open_tertiary_alarm',   // 三级: 打开三级报警器
            'open_tertiary_light',   // 三级: 打开三级报警灯
            'open_alarm_vibration',  // 三级: 打开警报震动
            'increase_fire_extinguisher' // 三级: 加大灭火器
        ];
        
        console.log('🔍 [步骤2] 开始检查控制命令...');
        
        // 检查数据中是否包含控制命令
        const commandsFound = {};
        for (const cmd of controlCommands) {
            if (data.hasOwnProperty(cmd)) {
                commandsFound[cmd] = data[cmd];
                console.log(`🎛️ [步骤2] 检测到控制命令: ${cmd} = ${data[cmd]}`);
            }
        }
        
        console.log('📊 [步骤3] 找到的命令总数:', Object.keys(commandsFound).length);
        console.log('📊 [步骤3] 命令对象:', JSON.stringify(commandsFound));
        
        // 如果找到控制命令，触发回调
        if (Object.keys(commandsFound).length > 0) {
            console.log('⚡ [步骤4] 准备触发 onCommandReceived 回调');
            console.log('⚡ [步骤4] 传递的参数:', JSON.stringify(commandsFound));
            console.log('⚡ [步骤4] this.triggerCallback 是否存在:', typeof this.triggerCallback);
            
            try {
                this.triggerCallback('onCommandReceived', commandsFound);
                console.log('✅ [步骤5] triggerCallback 调用完成');
            } catch (error) {
                console.error('❌ [步骤5] triggerCallback 调用失败:', error);
            }
        } else {
            console.log('⚠️ [步骤4] 未找到任何控制命令');
        }
        
        console.log('🔍 [完成] handleControlCommandsFromSensorData 执行结束');
    }
    
    /**
     * 处理控制命令
     */
    handleControlCommand(data) {
        console.log('控制命令:', data);
        this.triggerCallback('onCommandReceived', data);
    }
    
    /**
     * 处理警报数据
     */
    handleAlarmData(data) {
        console.log('警报数据:', data);
        this.triggerCallback('onSensorDataReceived', data);
    }
    
    /**
     * 添加消息到历史记录
     */
    addToHistory(topic, message) {
        this.messageHistory.unshift({
            topic,
            message,
            timestamp: new Date().toISOString()
        });
        
        // 限制历史记录大小
        if (this.messageHistory.length > this.maxHistorySize) {
            this.messageHistory = this.messageHistory.slice(0, this.maxHistorySize);
        }
    }
    
    /**
     * 注册回调函数
     * @param {string} event - 事件名称
     * @param {Function} callback - 回调函数
     */
    on(event, callback) {
        if (this.callbacks[event]) {
            this.callbacks[event].push(callback);
        }
    }
    
    /**
     * 触发回调函数
     */
    triggerCallback(event, data) {
        console.log(`🔔 触发回调: ${event}`, data);
        console.log(`📋 已注册的回调数量: ${this.callbacks[event] ? this.callbacks[event].length : 0}`);
        
        if (this.callbacks[event]) {
            this.callbacks[event].forEach(callback => {
                try {
                    callback(data);
                } catch (e) {
                    console.error(`回调函数执行错误 (${event}):`, e);
                }
            });
        } else {
            console.warn(`⚠️ 未找到回调函数: ${event}`);
        }
    }
    
    /**
     * 获取连接状态
     */
    getConnectionStatus() {
        return {
            isConnected: this.isConnected,
            host: this.host,
            port: this.port,
            clientId: this.clientId,
            subscribedTopics: [...this.subscribedTopics]
        };
    }
    
    /**
     * 获取消息历史
     */
    getMessageHistory() {
        return [...this.messageHistory];
    }
    
    /**
     * 获取最后的传感器数据
     */
    getLastSensorData() {
        return { ...this.lastSensorData };
    }
    
    /**
     * 清空消息历史
     */
    clearHistory() {
        this.messageHistory = [];
    }
    
    /**
     * 发送测试数据
     */
    sendTestData() {
        const temperature = 20 + Math.random() * 20;
        const humidity = 40 + Math.random() * 40;
        const smoke = Math.random() * 10;
        
        this.sendSensorData(temperature, humidity, smoke);
    }
    
    /**
     * 启动自动测试数据发送
     * @param {number} interval - 发送间隔（毫秒）
     */
    startAutoTest(interval = 2000) {
        if (this.testInterval) {
            clearInterval(this.testInterval);
        }
        
        this.testInterval = setInterval(() => {
            if (this.isConnected) {
                this.sendTestData();
            }
        }, interval);
        
        console.log(`✓ 已启动自动测试，间隔: ${interval}ms`);
    }
    
    /**
     * 停止自动测试
     */
    stopAutoTest() {
        if (this.testInterval) {
            clearInterval(this.testInterval);
            this.testInterval = null;
            console.log('✓ 已停止自动测试');
        }
    }
}

// 创建全局MQTT客户端实例
window.mqttClientManager = null;

// 页面加载完成后初始化
document.addEventListener('DOMContentLoaded', () => {
    window.mqttClientManager = new MQTTClientManager();
    console.log('MQTT客户端管理器已就绪');
});
