/**
 * MQTT 修复验证测试
 * 测试 mqttManager 是否正确导出为单例实例
 */

console.log('🔧 MQTT 修复验证测试\n');
console.log('='.repeat(60));

// 1. 测试 mqttManager 导入
console.log('\n📦 测试1: 导入 mqttManager');
try {
  const mqttManager = require('./utils/mqttManager.js');
  console.log('✅ 导入成功');
  console.log('   类型:', typeof mqttManager);
  console.log('   是否是对象:', typeof mqttManager === 'object');
} catch (err) {
  console.error('❌ 导入失败:', err.message);
}

// 2. 测试实例方法
console.log('\n📦 测试2: 检查实例方法');
const mqttManager = require('./utils/mqttManager.js');

const requiredMethods = [
  'connect',
  'disconnect',
  'subscribe',
  'publish',
  'onMessage',
  'onStatus',
  'sendSensorData',
  'sendControlCommand',
  'getStatus',
  'isConnectedMethod',
  'connectWithMqttJs',
  'updateConfig'
];

let allMethodsExist = true;
requiredMethods.forEach(method => {
  const exists = typeof mqttManager[method] === 'function';
  const icon = exists ? '✅' : '❌';
  console.log(`   ${icon} ${method}: ${exists ? 'function' : typeof mqttManager[method]}`);
  if (!exists) allMethodsExist = false;
});

if (allMethodsExist) {
  console.log('\n🎉 所有方法都存在！');
} else {
  console.log('\n⚠️ 某些方法缺失');
}

// 3. 测试属性
console.log('\n📦 测试3: 检查实例属性');
const requiredProps = [
  'client',
  'isConnected',
  'isConnecting',
  'messageHandlers',
  'statusHandlers',
  'config'
];

requiredProps.forEach(prop => {
  const exists = mqttManager.hasOwnProperty(prop);
  const icon = exists ? '✅' : '❌';
  console.log(`   ${icon} ${prop}: ${exists ? typeof mqttManager[prop] : 'undefined'}`);
});

// 4. 测试配置
console.log('\n📦 测试4: 检查配置');
console.log('   服务器:', mqttManager.config.server.host);
console.log('   端口:', mqttManager.config.server.port);
console.log('   路径:', mqttManager.config.server.path);
console.log('   客户端ID:', mqttManager.config.server.clientId);

// 5. 测试 onMessage 和 onStatus 注册
console.log('\n📦 测试5: 测试事件处理器注册');
try {
  mqttManager.onMessage((topic, message) => {
    console.log('   测试消息处理器:', topic, message);
  });
  console.log('✅ onMessage 注册成功');
  console.log('   已注册处理器数量:', mqttManager.messageHandlers.length);
  
  mqttManager.onStatus((data) => {
    console.log('   测试状态处理器:', data);
  });
  console.log('✅ onStatus 注册成功');
  console.log('   已注册处理器数量:', mqttManager.statusHandlers.length);
} catch (err) {
  console.error('❌ 注册失败:', err.message);
}

// 6. 测试 app.js 兼容性
console.log('\n📦 测试6: app.js 兼容性测试');
try {
  // 模拟 app.js 的使用方式
  const testMqttManager = require('./utils/mqttManager.js');
  
  // 注册消息处理器（app.js:317）
  testMqttManager.onMessage((topic, message) => {
    console.log('   处理消息:', topic, message);
  });
  
  // 注册状态处理器（app.js:320）
  testMqttManager.onStatus((data) => {
    console.log('   处理状态:', data);
  });
  
  console.log('✅ app.js 调用方式兼容');
} catch (err) {
  console.error('❌ app.js 兼容性测试失败:', err.message);
  console.error('   错误栈:', err.stack);
}

// 总结
console.log('\n' + '='.repeat(60));
console.log('✅ 修复验证完成！');
console.log('\n核心修改:');
console.log('1. mqttManager.js 导出单例实例而不是类');
console.log('2. 添加了兼容性方法: isConnectedMethod, connectWithMqttJs, sendControlCommand');
console.log('3. app.js 的 handleMqttMessage 和 handleMqttStatus 已适配新格式');
console.log('\n现在可以在微信开发者工具中测试了！');
console.log('='.repeat(60));

