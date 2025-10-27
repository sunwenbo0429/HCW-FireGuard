/**
 * MQTT管理器
 * 使用wx-mqtt库实现微信小程序的MQTT功能
 * 基于ban07 Qt项目的MQTT实现逻辑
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
    
    // 消息队列（用于离线时缓存）
    this.messageQueue = [];
    this.maxQueueSize = 100;
    
    console.log('[MqttManager] 初始化完成');
  }

  /**
   * 连接到MQTT服务器
   * @param {object} options - 连接选项（可选，覆盖默认配置）
   * @returns {Promise}
   */
  connect(options = {}) {
    return new Promise((resolve, reject) => {
      if (this.isConnected) {
        console.log('[MqttManager] 已经连接');
        resolve({ success: true, message: '已连接' });
        return;
      }

      if (this.isConnecting) {
        console.log('[MqttManager] 正在连接中...');
        reject({ success: false, message: '正在连接中' });
        return;
      }

      this.isConnecting = true;
      this.notifyStatus('connecting', '正在连接...');

      // 合并配置
      const connectOptions = {
        ...this.config.server,
        ...options
      };

      console.log('[MqttManager] 开始连接MQTT服务器:', connectOptions.host);

      try {
        // 使用微信小程序的WebSocket连接MQTT
        // 注意：需要引入mqtt.js或wx-mqtt库
        // 这里提供WebSocket连接的框架代码
        
        // 修正：使用正确的WebSocket协议
        // 端口8083用于ws://（非加密），端口8084用于wss://（加密）
        // ⚠️ 强制使用 ws:// 协议，因为小程序环境中 wss:// 需要证书验证
        const protocol = 'ws';  // 强制使用非加密协议
        const host = (connectOptions.host || '').trim();
        const port = connectOptions.port;
        const path = connectOptions.path || '/mqtt';
        
        // 验证服务器地址
        if (!host || host === '') {
          console.error('[MqttManager] ❌ 服务器地址为空');
          this.isConnecting = false;
          this.notifyStatus('error', '服务器地址不能为空');
          reject({ success: false, message: '服务器地址不能为空' });
          return;
        }
        
        // 构建URL
        const url = `${protocol}://${host}:${port}${path}`;
        
        console.log('[MqttManager] 连接参数:');
        console.log('  - 协议:', protocol);
        console.log('  - 服务器:', host);
        console.log('  - 端口:', port);
        console.log('  - 路径:', path);
        console.log('[MqttManager] 完整URL:', url);
        
        // 验证URL格式
        if (!url.startsWith('ws://') && !url.startsWith('wss://')) {
          console.error('[MqttManager] ❌ URL格式错误，必须以 ws:// 或 wss:// 开头');
          this.isConnecting = false;
          this.notifyStatus('error', 'URL格式错误');
          reject({ success: false, message: 'URL格式错误' });
          return;
        }
        
        console.log('[MqttManager] 📡 开始建立WebSocket连接...');
        
        wx.connectSocket({
          url: url,
          success: () => {
            console.log('[MqttManager] ✓ WebSocket连接请求已发送');
          },
          fail: (error) => {
            console.error('[MqttManager] ❌ WebSocket连接失败:', error);
            console.error('[MqttManager] 错误详情:', JSON.stringify(error));
            
            let errorMsg = '连接失败';
            if (error.errMsg) {
              if (error.errMsg.includes('domain list')) {
                errorMsg = '域名不在合法列表中。\n请在开发者工具中:\n1. 点击右上角"详情"\n2. 勾选"不校验合法域名"';
              } else if (error.errMsg.includes('invalid url')) {
                errorMsg = 'URL格式错误: ' + error.errMsg;
              } else {
                errorMsg = error.errMsg;
              }
            }
            
            this.isConnecting = false;
            this.notifyStatus('error', errorMsg);
            reject({ success: false, message: errorMsg, error });
          }
        });

        // WebSocket事件监听
        wx.onSocketOpen(() => {
          console.log('[MqttManager] ✓ MQTT连接成功！');
          this.isConnected = true;
          this.isConnecting = false;
          this.reconnectAttempts = 0;
          
          this.notifyStatus('connected', '已连接');
          
          // 自动订阅主题
          this.subscribeDefaultTopics();
          
          // 处理消息队列
          this.processMessageQueue();
          
          resolve({ success: true, message: '连接成功' });
        });

        wx.onSocketMessage((res) => {
          this.handleMessage(res.data);
        });

        wx.onSocketError((error) => {
          console.error('[MqttManager] WebSocket错误:', error);
          this.notifyStatus('error', '连接错误');
        });

        wx.onSocketClose(() => {
          console.log('[MqttManager] WebSocket连接关闭');
          this.isConnected = false;
          this.notifyStatus('disconnected', '连接断开');
          
          // 自动重连
          if (this.config.autoReconnect && 
              this.reconnectAttempts < this.config.maxReconnectAttempts) {
            this.scheduleReconnect();
          }
        });

      } catch (error) {
        console.error('[MqttManager] 连接异常:', error);
        this.isConnecting = false;
        this.notifyStatus('error', '连接异常');
        reject({ success: false, message: '连接异常', error });
      }
    });
  }

  /**
   * 使用mqtt.js库连接（推荐方式）
   * 需要先通过npm安装: npm install mqtt
   * 然后在小程序中引入
   */
  connectWithMqttJs(options = {}) {
    return new Promise((resolve, reject) => {
      if (this.isConnected) {
        resolve({ success: true, message: '已连接' });
        return;
      }

      try {
        // 引入mqtt库（需要先安装）
        const mqtt = require('../../lib/mqtt.min.js'); // 需要将mqtt.js放到项目中
        
        const connectOptions = {
          ...this.config.server,
          ...options,
          // 微信小程序专用配置
          wxs: wx,
          resubscribe: true
        };

        console.log('[MqttManager] 使用mqtt.js连接:', connectOptions.host);

        const url = `wxs://${connectOptions.host}:${connectOptions.port}${connectOptions.path}`;
        
        this.client = mqtt.connect(url, connectOptions);

        this.client.on('connect', () => {
          console.log('[MqttManager] ✓ MQTT连接成功！');
          this.isConnected = true;
          this.isConnecting = false;
          this.reconnectAttempts = 0;
          
          this.notifyStatus('connected', '已连接');
          this.subscribeDefaultTopics();
          this.processMessageQueue();
          
          resolve({ success: true, message: '连接成功' });
        });

        this.client.on('message', (topic, message) => {
          const messageStr = message.toString();
          console.log('[MqttManager] 📨 收到消息:', topic, messageStr);
          this.handleMessage(topic, messageStr);
        });

        this.client.on('error', (error) => {
          console.error('[MqttManager] MQTT错误:', error);
          this.notifyStatus('error', '连接错误: ' + error.message);
          reject({ success: false, message: '连接错误', error });
        });

        this.client.on('close', () => {
          console.log('[MqttManager] MQTT连接关闭');
          this.isConnected = false;
          this.notifyStatus('disconnected', '连接断开');
        });

        this.client.on('reconnect', () => {
          console.log('[MqttManager] 正在重连...');
          this.reconnectAttempts++;
          this.notifyStatus('reconnecting', `重连中 (${this.reconnectAttempts})`);
        });

      } catch (error) {
        console.error('[MqttManager] 连接异常:', error);
        reject({ success: false, message: '连接异常', error });
      }
    });
  }

  /**
   * 断开MQTT连接
   */
  disconnect() {
    if (this.client) {
      console.log('[MqttManager] 断开MQTT连接');
      this.client.end();
      this.client = null;
    }
    
    // 清除重连定时器
    if (this.reconnectTimer) {
      clearTimeout(this.reconnectTimer);
      this.reconnectTimer = null;
    }
    
    this.isConnected = false;
    this.isConnecting = false;
    this.notifyStatus('disconnected', '已断开');
  }

  /**
   * 订阅默认主题
   */
  subscribeDefaultTopics() {
    const topics = this.config.getSubscribeTopics();
    console.log('[MqttManager] 开始订阅主题...');
    
    topics.forEach(topic => {
      this.subscribe(topic);
    });
    
    console.log('[MqttManager] 订阅完成！共', topics.length, '个主题');
  }

  /**
   * 订阅主题
   * @param {string} topic - 主题名称
   * @param {number} qos - QoS等级（可选）
   */
  subscribe(topic, qos = this.config.defaultQoS) {
    if (!this.isConnected) {
      console.warn('[MqttManager] 未连接，无法订阅:', topic);
      return;
    }

    if (this.client && this.client.subscribe) {
      this.client.subscribe(topic, { qos }, (err) => {
        if (err) {
          console.error('[MqttManager] ❌ 订阅失败:', topic, err);
        } else {
          console.log('[MqttManager] ✓ 成功订阅:', topic);
        }
      });
    } else {
      // WebSocket方式需要手动实现订阅
      console.log('[MqttManager] [WebSocket] 订阅主题:', topic);
    }
  }

  /**
   * 取消订阅
   * @param {string} topic - 主题名称
   */
  unsubscribe(topic) {
    if (!this.isConnected || !this.client) {
      return;
    }

    if (this.client.unsubscribe) {
      this.client.unsubscribe(topic, (err) => {
        if (err) {
          console.error('[MqttManager] 取消订阅失败:', topic, err);
        } else {
          console.log('[MqttManager] 已取消订阅:', topic);
        }
      });
    }
  }

  /**
   * 发布消息
   * @param {string} topic - 主题
   * @param {string|object} message - 消息内容
   * @param {object} options - 发布选项
   */
  publish(topic, message, options = {}) {
    const messageStr = typeof message === 'object' 
      ? JSON.stringify(message) 
      : message;

    console.log('[MqttManager] 📤 发布消息:', topic, messageStr);

    if (!this.isConnected) {
      console.warn('[MqttManager] 未连接，消息加入队列');
      this.addToQueue(topic, messageStr, options);
      return;
    }

    const publishOptions = {
      qos: this.config.defaultQoS,
      retain: this.config.retain,
      ...options
    };

    if (this.client && this.client.publish) {
      this.client.publish(topic, messageStr, publishOptions, (err) => {
        if (err) {
          console.error('[MqttManager] ❌ 发布失败:', err);
        } else {
          console.log('[MqttManager] ✓ 发布成功');
        }
      });
    } else {
      // WebSocket方式
      try {
        wx.sendSocketMessage({
          data: messageStr,
          success: () => {
            console.log('[MqttManager] [WebSocket] 发送成功');
          },
          fail: (error) => {
            console.error('[MqttManager] [WebSocket] 发送失败:', error);
          }
        });
      } catch (error) {
        console.error('[MqttManager] 发送异常:', error);
      }
    }
  }

  /**
   * 发送控制命令
   * @param {string} commandKey - 命令键
   * @param {boolean} value - 命令值
   */
  sendControlCommand(commandKey, value) {
    const command = this.config.createControlCommand(commandKey, value);
    this.publish(this.config.topics.CONTROL_COMMAND, command);
    
    console.log('[MqttManager] 发送控制命令:', commandKey, '=', value);
  }

  /**
   * 发送传感器数据
   * @param {object} data - 传感器数据
   */
  sendSensorData(data) {
    const sensorData = this.config.createSensorData(data);
    this.publish(this.config.topics.SENSOR_DATA, sensorData);
    
    console.log('[MqttManager] 发送传感器数据:', sensorData);
  }

  /**
   * 发送烟雾警报
   * @param {string} status - 警报状态 (detected/clean)
   */
  sendSmokeAlarm(status) {
    const alarm = this.config.createSmokeAlarm(status);
    this.publish(this.config.topics.ALARM_SMOKE, alarm);
    
    console.log('[MqttManager] 发送烟雾警报:', status);
  }

  /**
   * 处理接收到的消息
   * @param {string} topic - 主题
   * @param {string} message - 消息内容
   */
  handleMessage(topic, message) {
    // 解析消息
    const parsed = this.config.parseMessage(topic, message);
    
    console.log('[MqttManager] 消息类型:', parsed.type);
    
    // 通知所有消息处理器
    this.messageHandlers.forEach(handler => {
      try {
        handler(parsed);
      } catch (error) {
        console.error('[MqttManager] 消息处理器错误:', error);
      }
    });
  }

  /**
   * 注册消息处理器
   * @param {function} handler - 处理函数
   */
  onMessage(handler) {
    if (typeof handler === 'function') {
      this.messageHandlers.push(handler);
    }
  }

  /**
   * 移除消息处理器
   * @param {function} handler - 处理函数
   */
  offMessage(handler) {
    const index = this.messageHandlers.indexOf(handler);
    if (index > -1) {
      this.messageHandlers.splice(index, 1);
    }
  }

  /**
   * 注册状态处理器
   * @param {function} handler - 处理函数
   */
  onStatus(handler) {
    if (typeof handler === 'function') {
      this.statusHandlers.push(handler);
    }
  }

  /**
   * 移除状态处理器
   * @param {function} handler - 处理函数
   */
  offStatus(handler) {
    const index = this.statusHandlers.indexOf(handler);
    if (index > -1) {
      this.statusHandlers.splice(index, 1);
    }
  }

  /**
   * 通知状态变化
   * @param {string} status - 状态
   * @param {string} message - 状态消息
   */
  notifyStatus(status, message) {
    console.log(`[MqttManager] 状态: ${status} - ${message}`);
    
    this.statusHandlers.forEach(handler => {
      try {
        handler(status, message);
      } catch (error) {
        console.error('[MqttManager] 状态处理器错误:', error);
      }
    });
  }

  /**
   * 添加消息到队列
   * @param {string} topic - 主题
   * @param {string} message - 消息
   * @param {object} options - 选项
   */
  addToQueue(topic, message, options) {
    if (this.messageQueue.length >= this.maxQueueSize) {
      this.messageQueue.shift(); // 移除最旧的消息
    }
    
    this.messageQueue.push({ topic, message, options, timestamp: Date.now() });
    console.log('[MqttManager] 消息加入队列，队列长度:', this.messageQueue.length);
  }

  /**
   * 处理消息队列
   */
  processMessageQueue() {
    if (this.messageQueue.length === 0) {
      return;
    }

    console.log('[MqttManager] 处理消息队列，共', this.messageQueue.length, '条');
    
    while (this.messageQueue.length > 0) {
      const item = this.messageQueue.shift();
      this.publish(item.topic, item.message, item.options);
    }
  }

  /**
   * 安排重连
   */
  scheduleReconnect() {
    if (this.reconnectTimer) {
      return;
    }

    this.reconnectAttempts++;
    const delay = this.config.reconnectDelay * this.reconnectAttempts;
    
    console.log(`[MqttManager] ${delay}ms 后进行第 ${this.reconnectAttempts} 次重连`);
    
    this.reconnectTimer = setTimeout(() => {
      this.reconnectTimer = null;
      this.connect().catch(error => {
        console.error('[MqttManager] 重连失败:', error);
      });
    }, delay);
  }

  /**
   * 检查是否已连接（方法形式）
   * @returns {boolean} 是否连接
   */
  isConnectedMethod() {
    return this.isConnected;
  }

  /**
   * 注册事件监听器（兼容API）
   * @param {string} event - 事件名称 (connected, disconnected, error, message)
   * @param {function} callback - 回调函数
   */
  on(event, callback) {
    if (event === 'message') {
      this.onMessage(callback);
    } else {
      // 对于状态事件，包装成状态处理器
      this.onStatus((status, message) => {
        if (status === event) {
          callback(message);
        }
      });
    }
  }

  /**
   * 发布传感器数据（别名方法）
   * @param {object} data - 传感器数据
   */
  publishSensorData(data) {
    this.sendSensorData(data);
  }

  /**
   * 获取连接状态
   * @returns {object} 状态信息
   */
  getStatus() {
    return {
      isConnected: this.isConnected,
      isConnecting: this.isConnecting,
      reconnectAttempts: this.reconnectAttempts,
      queueSize: this.messageQueue.length,
      clientId: this.config.server.clientId
    };
  }

  /**
   * 清空消息队列
   */
  clearQueue() {
    this.messageQueue = [];
    console.log('[MqttManager] 消息队列已清空');
  }

  /**
   * 更新MQTT配置
   * @param {object} newConfig - 新的配置对象
   */
  updateConfig(newConfig) {
    console.log('[MqttManager] 更新配置:', newConfig);
    
    // 如果正在连接或已连接，先断开
    if (this.isConnected || this.isConnecting) {
      console.log('[MqttManager] 断开现有连接以应用新配置');
      this.disconnect();
    }
    
    // 更新配置
    if (newConfig.host) {
      this.config.server.host = newConfig.host;
    }
    if (newConfig.server) {
      this.config.server.host = newConfig.server;
    }
    if (newConfig.port) {
      this.config.server.port = newConfig.port;
    }
    if (newConfig.username !== undefined) {
      this.config.server.username = newConfig.username;
    }
    if (newConfig.password !== undefined) {
      this.config.server.password = newConfig.password;
    }
    if (newConfig.clientId) {
      this.config.server.clientId = newConfig.clientId;
    }
    
    console.log('[MqttManager] 配置已更新:', {
      host: this.config.server.host,
      port: this.config.server.port,
      username: this.config.server.username ? '***' : '(empty)'
    });
  }
}

// 创建单例
const mqttManager = new MqttManager();

module.exports = mqttManager;

