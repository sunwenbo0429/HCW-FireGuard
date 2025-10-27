// pages/mqtt-test/mqtt-test.js
const mqttConfig = require('../../utils/mqttConfig.js');
const mqttManager = require('../../utils/mqttManager.js');

// ✅ 使用全局 mqttManager，确保与首页状态同步

Page({
  data: {
    // 服务器配置
    mqttHost: '127.0.0.1',
    mqttPort: 8083,
    mqttPath: '/mqtt',
    
    // 📋 服务器地址选项
    serverOptions: ['120.55.7.128', '218.244.140.203'],
    
    // 连接状态
    connected: false,
    connecting: false,
    statusText: '未连接',
    
    // 订阅
    subscribeTopic: 'home/sensor/data',
    subscribedTopics: [],
    
    // 发布
    publishTopic: 'home/control/command',
    publishMessage: '{"test": true}',
    
    // 日志
    logs: []
  },

  onLoad() {
    // 从配置加载默认值
    this.setData({
      mqttHost: mqttConfig.server.host,
      mqttPort: mqttConfig.server.port,
      mqttPath: mqttConfig.server.path
    });
    
    // 设置MQTT回调
    this.setupMqttCallbacks();
    
    // ✅ 同步当前连接状态
    this.syncConnectionStatus();
    
    this.addLog('页面已加载，准备就绪');
  },

  /**
   * ✅ 页面显示时同步状态（每次进入页面都会调用）
   */
  onShow() {
    console.log('[MQTT测试] 页面显示，同步连接状态');
    this.syncConnectionStatus();
  },

  /**
   * ✅ 同步连接状态（包括按钮状态）
   */
  syncConnectionStatus() {
    const isConnected = mqttManager.isConnected;
    console.log('[MQTT测试] 同步状态 - 是否已连接:', isConnected);
    
    this.setData({
      connected: isConnected,
      connecting: false,  // ✅ 重置 connecting 状态
      statusText: isConnected ? '✅ 已连接' : '❌ 未连接'
    });
    
    if (isConnected) {
      this.addLog('📡 已连接到MQTT服务器');
    }
  },

  /**
   * 设置MQTT回调函数
   */
  setupMqttCallbacks() {
    // 连接成功
    mqttManager.on('connect', () => {
      console.log('[MQTT测试] 连接成功');
      this.setData({
        connected: true,
        connecting: false,
        statusText: '✅ 已连接'
      });
      this.addLog('✅ MQTT连接成功！');
    });

    // 收到消息
    mqttManager.on('message', (topic, message) => {
      console.log('[MQTT测试] 收到消息:', topic, message);
      this.addLog(`📥 收到消息 [${topic}]: ${message}`);
    });

    // 连接关闭
    mqttManager.on('close', () => {
      console.log('[MQTT测试] 连接关闭');
      this.setData({
        connected: false,
        connecting: false,
        statusText: '❌ 已断开'
      });
      this.addLog('❌ MQTT连接已关闭');
    });

    // 主动断开连接
    mqttManager.on('disconnected', () => {
      console.log('[MQTT测试] 主动断开连接');
      this.setData({
        connected: false,
        connecting: false,
        statusText: '❌ 已断开'
      });
      this.addLog('✅ 已断开MQTT连接');
    });

    // 连接错误
    mqttManager.on('error', (err) => {
      console.error('[MQTT测试] 连接错误:', err);
      this.setData({
        connected: false,
        connecting: false,
        statusText: '❌ 连接失败'
      });
      this.addLog('❌ 连接错误: ' + JSON.stringify(err));
    });
  },

  /**
   * 输入框事件
   */
  onHostInput(e) {
    this.setData({ mqttHost: e.detail.value });
  },

  /**
   * 📋 选择服务器地址
   */
  onServerSelect(e) {
    const selectedIndex = e.detail.value;
    const selectedServer = this.data.serverOptions[selectedIndex];
    
    this.setData({ 
      mqttHost: selectedServer 
    });
    
    wx.showToast({
      title: `已选择: ${selectedServer}`,
      icon: 'success',
      duration: 1500
    });
    
    this.addLog(`选择服务器地址: ${selectedServer}`);
    console.log('[MQTT测试] 选择服务器地址:', selectedServer);
  },

  onPortInput(e) {
    this.setData({ mqttPort: parseInt(e.detail.value) || 8083 });
  },

  onPathInput(e) {
    this.setData({ mqttPath: e.detail.value });
  },

  onSubscribeTopicInput(e) {
    this.setData({ subscribeTopic: e.detail.value });
  },

  onPublishTopicInput(e) {
    this.setData({ publishTopic: e.detail.value });
  },

  onPublishMessageInput(e) {
    this.setData({ publishMessage: e.detail.value });
  },

  /**
   * 快速配置按钮
   */
  useLocalServer() {
    this.setData({
      mqttHost: '127.0.0.1',
      mqttPort: 8083,
      mqttPath: '/mqtt'
    });
    this.addLog('切换到本地服务器配置');
    
    wx.showToast({
      title: '已设置为本地服务器',
      icon: 'success'
    });
  },

  usePublicServer() {
    this.setData({
      mqttHost: 'broker.emqx.io',
      mqttPort: 8083,
      mqttPath: '/mqtt'
    });
    this.addLog('切换到公共测试服务器');
    
    wx.showToast({
      title: '已设置为公共服务器',
      icon: 'success'
    });
  },

  /**
   * ✅ 连接MQTT（使用自定义配置，同步到全局）
   */
  async connectMqtt() {
    const { mqttHost, mqttPort, mqttPath } = this.data;
    
    if (!mqttHost) {
      wx.showToast({
        title: '请输入服务器地址',
        icon: 'none'
      });
      return;
    }

    this.setData({
      connecting: true,
      statusText: '⏳ 连接中...'
    });

    this.addLog(`正在连接到 ws://${mqttHost}:${mqttPort}${mqttPath}...`);

    try {
      // ✅ 使用 mqttManager 连接，会自动同步到首页
      await mqttManager.connect({
        host: mqttHost,
        port: mqttPort,
        path: mqttPath
      });
      
      // 连接成功后自动订阅默认主题
      this.addLog('正在订阅默认主题...');
      
      wx.showToast({
        title: '连接成功',
        icon: 'success'
      });
    } catch (err) {
      console.error('[MQTT测试] 连接失败:', err);
      this.setData({
        connecting: false,
        statusText: '❌ 连接失败'
      });
      this.addLog('❌ 连接失败: ' + JSON.stringify(err));
      
      wx.showModal({
        title: '连接失败',
        content: err.message || '无法连接到MQTT服务器，请检查服务器地址和端口',
        showCancel: false
      });
    }
  },

  /**
   * ✅ 断开连接（同步到全局）
   */
  disconnectMqtt() {
    this.addLog('正在断开连接...');
    
    // ✅ 使用 mqttManager 断开，会自动同步到首页
    mqttManager.disconnect();
    
    // ✅ 立即更新状态（确保按钮可用）
    this.setData({
      connected: false,
      connecting: false,
      statusText: '❌ 已断开',
      subscribedTopics: []
    });
    
    wx.showToast({
      title: '已断开连接',
      icon: 'none'
    });
  },

  /**
   * ✅ 订阅主题
   */
  async subscribe() {
    const { subscribeTopic, subscribedTopics } = this.data;
    
    if (!subscribeTopic) {
      wx.showToast({
        title: '请输入主题',
        icon: 'none'
      });
      return;
    }

    if (subscribedTopics.includes(subscribeTopic)) {
      wx.showToast({
        title: '已订阅该主题',
        icon: 'none'
      });
      return;
    }

    this.addLog(`正在订阅主题: ${subscribeTopic}...`);

    try {
      await mqttManager.subscribe(subscribeTopic, 0);
      
      subscribedTopics.push(subscribeTopic);
      this.setData({ 
        subscribedTopics,
        subscribeTopic: ''
      });
      
      this.addLog(`✅ 订阅成功: ${subscribeTopic}`);
      
      wx.showToast({
        title: '订阅成功',
        icon: 'success'
      });
    } catch (err) {
      console.error('[MQTT测试] 订阅失败:', err);
      this.addLog(`❌ 订阅失败: ${subscribeTopic} - ${err.message}`);
      
      wx.showToast({
        title: '订阅失败',
        icon: 'none'
      });
    }
  },

  /**
   * ✅ 发布消息
   */
  async publish() {
    const { publishTopic, publishMessage } = this.data;
    
    if (!publishTopic) {
      wx.showToast({
        title: '请输入主题',
        icon: 'none'
      });
      return;
    }

    if (!publishMessage) {
      wx.showToast({
        title: '请输入消息内容',
        icon: 'none'
      });
      return;
    }

    this.addLog(`正在发布消息 [${publishTopic}]: ${publishMessage}...`);

    try {
      await mqttManager.publish(publishTopic, publishMessage, 0);
      
      this.addLog(`📤 发布成功 [${publishTopic}]: ${publishMessage}`);
      
      wx.showToast({
        title: '发布成功',
        icon: 'success'
      });
    } catch (err) {
      console.error('[MQTT测试] 发布失败:', err);
      this.addLog(`❌ 发布失败: ${err.message || '未知错误'}`);
      
      wx.showToast({
        title: '发布失败',
        icon: 'none'
      });
    }
  },

  /**
   * 清空日志
   */
  clearLog() {
    this.setData({ logs: [] });
  },

  /**
   * 添加日志
   */
  addLog(message) {
    const now = new Date();
    const time = `${now.getHours().toString().padStart(2, '0')}:${now.getMinutes().toString().padStart(2, '0')}:${now.getSeconds().toString().padStart(2, '0')}`;
    
    const logs = this.data.logs;
    logs.unshift({
      time: time,
      message: message
    });
    
    // 只保留最近50条日志
    if (logs.length > 50) {
      logs.pop();
    }
    
    this.setData({ logs });
    console.log(`[${time}] ${message}`);
  },

  onUnload() {
    // 页面卸载时断开连接
    if (this.data.connected) {
      mqttClient.disconnect();
    }
  }
});
