/**
 * 🚨 紧急修复脚本 - 强制使用 ws://broker.emqx.io:8083/mqtt
 * 
 * 在微信开发者工具的控制台（Console）中执行此代码
 */

console.log('━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━');
console.log('🚨 开始强制修复MQTT配置...');
console.log('━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━');

// 步骤1：清除所有缓存
console.log('\n📋 步骤1：清除所有缓存');
try {
  wx.clearStorageSync();
  console.log('✅ 本地存储已清除');
} catch (e) {
  console.error('❌ 清除失败:', e);
}

// 步骤2：强制设置正确的配置
console.log('\n📋 步骤2：强制设置配置');
try {
  const app = getApp();
  
  // ⚠️ 重点：强制使用 ws:// 和端口 8083
  const correctConfig = {
    host: 'broker.emqx.io',
    port: 8083,  // ← 非加密端口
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
    console.log('✅ 全局配置已更新');
  }
  
  // 保存到本地存储
  wx.setStorageSync('mqtt_config', correctConfig);
  console.log('✅ 配置已保存');
  
  // 显示配置
  console.log('\n📊 当前配置:');
  console.log('   Host:', correctConfig.host);
  console.log('   Port:', correctConfig.port, '← 应该是 8083');
  console.log('   Path:', correctConfig.path);
  
  // 计算预期的URL
  const protocol = correctConfig.port === 8083 ? 'ws' : 'wss';
  const expectedURL = `${protocol}://${correctConfig.host}:${correctConfig.port}${correctConfig.path}`;
  console.log('\n🎯 预期连接URL:');
  console.log('   ' + expectedURL);
  
  if (expectedURL === 'ws://broker.emqx.io:8083/mqtt') {
    console.log('   ✅ 配置正确！');
  } else {
    console.warn('   ⚠️ 配置错误！应该是: ws://broker.emqx.io:8083/mqtt');
  }
  
} catch (e) {
  console.error('❌ 设置配置失败:', e);
}

// 步骤3：检查mqttManager
console.log('\n📋 步骤3：检查MQTT管理器');
try {
  const app = getApp();
  const mqttManager = app.globalData.mqttManager;
  
  if (mqttManager) {
    console.log('✅ MQTT管理器存在');
    
    // 检查配置
    if (mqttManager.config && mqttManager.config.server) {
      console.log('   当前服务器配置:');
      console.log('   - Host:', mqttManager.config.server.host);
      console.log('   - Port:', mqttManager.config.server.port);
      
      // 如果端口不对，强制修改
      if (mqttManager.config.server.port !== 8083) {
        console.warn('   ⚠️ 端口不正确，正在修复...');
        mqttManager.config.server.port = 8083;
        mqttManager.config.server.host = 'broker.emqx.io';
        mqttManager.config.server.path = '/mqtt';
        console.log('   ✅ 已强制修改为 8083');
      }
    }
    
    // 断开现有连接
    if (mqttManager.isConnected) {
      console.log('   ℹ️ 检测到已有连接，正在断开...');
      mqttManager.disconnect();
      console.log('   ✅ 连接已断开');
    }
  } else {
    console.warn('⚠️ MQTT管理器未初始化');
  }
} catch (e) {
  console.error('❌ 检查失败:', e);
}

console.log('\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━');
console.log('✅ 修复完成！');
console.log('━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━');

console.log('\n📝 后续步骤:');
console.log('1. 点击工具栏的"编译"按钮');
console.log('2. 进入"MQTT测试"页面');
console.log('3. 点击"连接"按钮');
console.log('4. 查看控制台，确认URL是: ws://broker.emqx.io:8083/mqtt');
console.log('   （不是 wss://，不是 8883 端口！）');

console.log('\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n');

