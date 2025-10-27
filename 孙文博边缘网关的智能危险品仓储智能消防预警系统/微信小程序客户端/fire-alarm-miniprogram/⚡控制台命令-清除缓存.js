/**
 * 🚨 紧急修复脚本 - 清除所有缓存并重置为正确配置
 * 
 * 使用方法：
 * 1. 打开微信开发者工具
 * 2. 打开控制台（Console）
 * 3. 复制下面的代码并粘贴到控制台
 * 4. 按回车执行
 */

console.log('━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━');
console.log('🚨 开始清除所有缓存并重置配置...');
console.log('━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━');

// 步骤1：清除所有本地存储
console.log('\n📋 步骤1：清除本地存储');
try {
  wx.clearStorageSync();
  console.log('✅ 本地存储已清除');
} catch (e) {
  console.error('❌ 清除本地存储失败:', e);
}

// 步骤2：重置全局MQTT配置
console.log('\n📋 步骤2：重置全局MQTT配置');
try {
  const app = getApp();
  
  // 设置正确的配置
  const correctConfig = {
    host: 'broker.emqx.io',
    port: 8083,  // ✓ 正确的端口
    path: '/mqtt',
    clientId: 'FireAlarmMiniProgram_' + Math.random().toString(16).substr(2, 8),
    username: '',
    password: '',
    keepalive: 60,
    clean: true,
    reconnectPeriod: 1000,
    connectTimeout: 30000
  };
  
  // 更新全局配置
  if (app.globalData.mqttConfig) {
    app.globalData.mqttConfig.server = correctConfig;
    console.log('✅ 全局MQTT配置已更新:', app.globalData.mqttConfig.server);
  }
  
  // 保存到本地存储
  wx.setStorageSync('mqtt_config', correctConfig);
  console.log('✅ 配置已保存到本地存储');
  
} catch (e) {
  console.error('❌ 重置全局配置失败:', e);
}

// 步骤3：验证配置
console.log('\n📋 步骤3：验证配置');
try {
  const app = getApp();
  const config = app.globalData.mqttConfig?.server;
  const storage = wx.getStorageSync('mqtt_config');
  
  console.log('━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━');
  console.log('📊 当前配置状态：');
  console.log('━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━');
  
  console.log('\n1️⃣ 全局配置：');
  console.log('   服务器:', config?.host);
  console.log('   端口:', config?.port);
  console.log('   路径:', config?.path);
  
  console.log('\n2️⃣ 本地存储：');
  console.log('   服务器:', storage?.host);
  console.log('   端口:', storage?.port);
  console.log('   路径:', storage?.path);
  
  // 检查端口是否正确
  if (config?.port === 8083 && storage?.port === 8083) {
    console.log('\n✅ 配置正确！端口已设置为 8083');
  } else {
    console.warn('\n⚠️ 配置可能不正确！');
    if (config?.port !== 8083) {
      console.warn('   全局配置端口:', config?.port, '(应该是 8083)');
    }
    if (storage?.port !== 8083) {
      console.warn('   本地存储端口:', storage?.port, '(应该是 8083)');
    }
  }
  
  // 构建预期的连接URL
  const protocol = config?.port === 8083 ? 'ws' : 'wss';
  const expectedURL = `${protocol}://${config?.host}:${config?.port}${config?.path}`;
  
  console.log('\n3️⃣ 预期连接URL：');
  console.log('   ', expectedURL);
  
  if (expectedURL === 'ws://broker.emqx.io:8083/mqtt') {
    console.log('   ✅ URL正确！');
  } else {
    console.warn('   ⚠️ URL不正确！应该是: ws://broker.emqx.io:8083/mqtt');
  }
  
} catch (e) {
  console.error('❌ 验证配置失败:', e);
}

// 步骤4：断开现有连接（如果有）
console.log('\n📋 步骤4：断开现有MQTT连接');
try {
  const app = getApp();
  const mqttManager = app.globalData.mqttManager;
  
  if (mqttManager) {
    if (mqttManager.isConnected) {
      console.log('⚠️ 检测到已有连接，正在断开...');
      mqttManager.disconnect();
      console.log('✅ 连接已断开');
    } else {
      console.log('ℹ️ 当前没有活动连接');
    }
  } else {
    console.log('ℹ️ MQTT管理器未初始化');
  }
} catch (e) {
  console.error('❌ 断开连接失败:', e);
}

// 完成
console.log('\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━');
console.log('✅ 清除缓存和重置配置完成！');
console.log('━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━');

console.log('\n📝 后续步骤：');
console.log('1. 点击"编译"按钮重新编译小程序');
console.log('2. 进入"MQTT测试"页面');
console.log('3. 点击"连接"按钮');
console.log('4. 查看控制台输出，确认URL是: ws://broker.emqx.io:8083/mqtt');

console.log('\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n');

