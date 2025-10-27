/**
 * MQTT管理器 - 新版本
 * 使用自定义 WxMqtt 库实现完整的 MQTT 协议
 */

const mqttConfig = require('./mqttConfig.js');
const WxMqtt = require('./wxMqtt.js');

class MqttManager {
  constructor() {
    this.client = null;
    this.isConnected = false;
    this.isConnecting = false;
    this.reconnectAttempts = 0;
    this.reconnectTimer = null;
    this.messageHandlers = [];
    this.statusHandlers = [];
    this.config = mqttConfig;
    this.manualDisconnect = false; // 标记是否为主动断开
    
    console.log('[MqttManager] 初始化完成');
  }

  /**
   * 连接到MQTT服务器
   */
  connect(options = {}) {
    return new Promise((resolve, reject) => {
      if (this.isConnected) {
        console.log('[MqttManager] 已连接');
        resolve({ success: true, message: '已连接' });
        return;
      }

      if (this.isConnecting) {
        console.log('[MqttManager] 正在连接中...');
        reject({ success: false, message: '正在连接中' });
        return;
      }

      this.isConnecting = true;
      this.manualDisconnect = false; // 重置手动断开标志
      this.notifyStatus('connecting', '正在连接...');

      const connectOptions = {
        ...this.config.server,
        ...options
      };

      console.log('[MqttManager] ====================================');
      console.log('[MqttManager] 🚀 开始连接MQTT服务器');
      console.log('[MqttManager] 服务器:', connectOptions.host);
      console.log('[MqttManager] 端口:', connectOptions.port);
      console.log('[MqttManager] 路径:', connectOptions.path);
      console.log('[MqttManager] 客户端ID:', connectOptions.clientId);
      console.log('[MqttManager] ====================================');

      // ✅ 添加连接超时机制（15秒）
      const connectionTimeout = setTimeout(() => {
        if (this.isConnecting) {
          console.error('[MqttManager] ⏰ 连接超时！');
          this.isConnecting = false;
          this.isConnected = false;
          
          // 断开并清理
          if (this.client) {
            try {
              this.client.end();
            } catch (e) {
              console.error('[MqttManager] 清理超时连接时出错:', e);
            }
            this.client = null;
          }
          
          this.notifyStatus('error', '连接超时');
          reject({ success: false, message: '连接超时，请检查网络或服务器地址' });
        }
      }, 15000); // 15秒超时

      try {
        // 创建 WxMqtt 客户端
        this.client = new WxMqtt();
        
        // 设置事件回调
        this.client.on('connect', () => {
          console.log('[MqttManager] ✅✅✅ MQTT连接成功！✅✅✅');
          clearTimeout(connectionTimeout); // ✅ 清除超时定时器
          this.isConnected = true;
          this.isConnecting = false;
          this.reconnectAttempts = 0;
          
          this.notifyStatus('connected', '已连接');
          
          // 自动订阅主题
          this.subscribeDefaultTopics();
          
          resolve({ success: true, message: '连接成功' });
        });
        
        this.client.on('message', (topic, message) => {
          console.log('[MqttManager] 📩 收到消息 - 主题:', topic, '内容:', message);
          
          // 通知所有消息处理器
          this.messageHandlers.forEach(handler => {
            try {
              handler(topic, message);
            } catch (err) {
              console.error('[MqttManager] 消息处理器错误:', err);
            }
          });
        });
        
        this.client.on('close', () => {
          console.log('[MqttManager] ⚠️ 连接关闭');
          clearTimeout(connectionTimeout); // ✅ 清除超时定时器
          this.isConnected = false;
          this.isConnecting = false;
          this.notifyStatus('disconnected', '连接断开');
          
          // 自动重连（仅在非主动断开时）
          if (!this.manualDisconnect && 
              this.config.autoReconnect && 
              this.reconnectAttempts < this.config.maxReconnectAttempts) {
            console.log('[MqttManager] 连接意外断开，准备自动重连...');
            this.scheduleReconnect();
          } else if (this.manualDisconnect) {
            console.log('[MqttManager] 主动断开连接，不进行自动重连');
          }
        });
        
        this.client.on('error', (error) => {
          console.error('[MqttManager] ❌ 连接错误:', error);
          clearTimeout(connectionTimeout); // ✅ 清除超时定时器
          this.isConnecting = false;
          this.notifyStatus('error', '连接错误');
          reject({ success: false, message: '连接错误', error });
        });
        
        // 发起连接
        console.log('[MqttManager] 📡 正在建立连接...');
        this.client.connect(connectOptions)
          .then(() => {
            console.log('[MqttManager] 连接流程已启动，等待 CONNACK...');
          })
          .catch((err) => {
            console.error('[MqttManager] ❌ 连接失败:', err);
            this.isConnecting = false;
            this.notifyStatus('error', err.message || '连接失败');
            reject(err);
          });

      } catch (error) {
        console.error('[MqttManager] ❌ 连接异常:', error);
        this.isConnecting = false;
        this.notifyStatus('error', '连接异常');
        reject({ success: false, message: '连接异常', error });
      }
    });
  }

  /**
   * 断开连接
   */
  disconnect() {
    console.log('[MqttManager] ====================================');
    console.log('[MqttManager] 🔌 主动断开MQTT连接');
    console.log('[MqttManager] ====================================');
    
    // 设置主动断开标志，阻止自动重连
    this.manualDisconnect = true;
    
    // 清除重连定时器
    if (this.reconnectTimer) {
      clearTimeout(this.reconnectTimer);
      this.reconnectTimer = null;
      console.log('[MqttManager] ✅ 已清除重连定时器');
    }
    
    // 重置重连计数
    this.reconnectAttempts = 0;
    
    // 断开客户端连接
    if (this.client) {
      console.log('[MqttManager] 📡 正在关闭WebSocket连接...');
      this.client.disconnect();
      this.client = null;
      console.log('[MqttManager] ✅ WebSocket连接已关闭');
    }
    
    // 更新状态
    this.isConnected = false;
    this.isConnecting = false;
    
    // 清空消息处理器（可选：如果需要完全停止接收数据）
    // this.messageHandlers = [];
    
    this.notifyStatus('disconnected', '已断开');
    
    console.log('[MqttManager] ====================================');
    console.log('[MqttManager] ✅ 断开连接完成');
    console.log('[MqttManager] - 连接状态: 已断开');
    console.log('[MqttManager] - 不会自动重连');
    console.log('[MqttManager] - 不再接收数据');
    console.log('[MqttManager] ====================================');
  }

  /**
   * 订阅主题
   */
  subscribe(topic, qos = 0) {
    if (!this.isConnected || !this.client) {
      console.error('[MqttManager] 未连接，无法订阅');
      return Promise.reject({ success: false, message: '未连接' });
    }

    console.log('[MqttManager] 📫 订阅主题:', topic);
    return this.client.subscribe(topic, qos);
  }

  /**
   * 发布消息
   */
  publish(topic, message, qos = 0) {
    if (!this.isConnected || !this.client) {
      console.error('[MqttManager] 未连接，无法发布');
      return Promise.reject({ success: false, message: '未连接' });
    }

    console.log('[MqttManager] 📤 发布消息 - 主题:', topic, '内容:', message);
    return this.client.publish(topic, message, qos);
  }

  /**
   * 发送传感器数据
   */
  sendSensorData(data) {
    const sensorData = this.config.createSensorData(data);
    this.publish(this.config.topics.SENSOR_DATA, sensorData);
    
    console.log('[MqttManager] 发送传感器数据:', sensorData);
  }

  /**
   * 发布传感器数据（兼容性方法）
   */
  publishSensorData(data) {
    this.sendSensorData(data);
  }

  /**
   * 订阅默认主题
   */
  subscribeDefaultTopics() {
    console.log('[MqttManager] 订阅默认主题...');
    
    const topics = [
      this.config.topics.SENSOR_DATA,
      this.config.topics.CONTROL_COMMAND,
      this.config.topics.STATUS,
      this.config.topics.ALARM_SMOKE,
      this.config.topics.ALARM_GAS,
      this.config.topics.ALARM_TVOC,
      this.config.topics.ALARM_GAS_LEAK,      // ✅ 新增：气体泄漏警报
      this.config.topics.ALARM_TEMPERATURE,   // ✅ 新增：温度警报
      this.config.topics.ALARM_HUMIDITY       // ✅ 新增：湿度警报
    ];

    topics.forEach(topic => {
      this.subscribe(topic)
        .then(() => {
          console.log('[MqttManager] ✅ 订阅成功:', topic);
        })
        .catch((err) => {
          console.error('[MqttManager] ❌ 订阅失败:', topic, err);
        });
    });
  }

  /**
   * 注册消息处理器
   */
  onMessage(handler) {
    this.messageHandlers.push(handler);
  }

  /**
   * 注册状态变化处理器
   */
  onStatus(handler) {
    this.statusHandlers.push(handler);
  }

  /**
   * 兼容性方法：监听事件
   * 为了兼容现有代码，提供 on 方法
   */
  on(event, handler) {
    if (event === 'connect' || event === 'connected') {
      // ✅ 支持 'connect' 和 'connected' 两种写法
      this.onStatus((data) => {
        if (data.status === 'connected') {
          handler();
        }
      });
    } else if (event === 'close' || event === 'disconnected') {
      // ✅ 支持 'close' 和 'disconnected' 两种写法
      this.onStatus((data) => {
        if (data.status === 'disconnected') {
          handler();
        }
      });
    } else if (event === 'error') {
      this.onStatus((data) => {
        if (data.status === 'error') {
          handler({ message: data.message });
        }
      });
    } else if (event === 'message') {
      this.onMessage(handler);
    } else {
      console.warn('[MqttManager] 未知事件类型:', event);
    }
  }

  /**
   * 通知状态变化
   */
  notifyStatus(status, message) {
    console.log('[MqttManager] 状态变化:', status, message);
    
    this.statusHandlers.forEach(handler => {
      try {
        handler({ status, message });
      } catch (err) {
        console.error('[MqttManager] 状态处理器错误:', err);
      }
    });
  }

  /**
   * 计划重连
   */
  scheduleReconnect() {
    if (this.reconnectTimer) {
      return;
    }

    this.reconnectAttempts++;
    const delay = Math.min(1000 * Math.pow(2, this.reconnectAttempts), 30000);

    console.log(`[MqttManager] 将在 ${delay}ms 后重连 (尝试 ${this.reconnectAttempts}/${this.config.maxReconnectAttempts})`);

    this.reconnectTimer = setTimeout(() => {
      this.reconnectTimer = null;
      this.connect();
    }, delay);
  }

  /**
   * 获取连接状态
   */
  getStatus() {
    return {
      connected: this.isConnected,
      connecting: this.isConnecting,
      reconnectAttempts: this.reconnectAttempts
    };
  }

  /**
   * 连接状态方法（兼容性方法）
   */
  isConnectedMethod() {
    return this.isConnected;
  }

  /**
   * 使用 MQTT.js 风格连接（兼容旧版本）
   */
  connectWithMqttJs(options = {}) {
    return this.connect(options);
  }

  /**
   * 发送控制命令（兼容性方法）
   */
  sendControlCommand(commandKey, value) {
    const command = this.config.createControlCommand(commandKey, value);
    const message = JSON.stringify(command);
    return this.publish(this.config.topics.CONTROL_COMMAND, message);
  }

  /**
   * 更新配置（兼容性方法）
   */
  updateConfig(newConfig) {
    Object.assign(this.config.server, newConfig);
    console.log('[MqttManager] 配置已更新:', this.config.server);
  }
}

// 导出单例实例（而不是类）
module.exports = new MqttManager();

