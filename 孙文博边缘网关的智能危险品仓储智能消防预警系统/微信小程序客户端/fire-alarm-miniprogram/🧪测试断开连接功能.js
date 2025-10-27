/**
 * 🧪 测试断开连接功能
 * 
 * 使用方法：
 * 1. 在小程序开发工具的控制台中
 * 2. 复制并粘贴这段代码
 * 3. 按回车执行
 */

console.log('====================================');
console.log('🧪 开始测试断开连接功能');
console.log('====================================');

// 获取应用实例
const app = getApp();

if (!app) {
  console.error('❌ 无法获取应用实例');
} else {
  console.log('✅ 应用实例获取成功');
  
  // 检查 mqttManager
  const mqttManager = app.globalData.mqttManager;
  
  if (!mqttManager) {
    console.error('❌ mqttManager 未初始化');
  } else {
    console.log('✅ mqttManager 已初始化');
    
    // 显示当前连接状态
    console.log('');
    console.log('📊 当前连接状态：');
    console.log('  - isConnected:', mqttManager.isConnected);
    console.log('  - isConnecting:', mqttManager.isConnecting);
    console.log('  - reconnectAttempts:', mqttManager.reconnectAttempts);
    console.log('');
    
    // 测试断开功能
    if (mqttManager.isConnected) {
      console.log('🔌 当前已连接，测试断开功能...');
      console.log('');
      
      // 监听断开事件
      mqttManager.onStatus((statusInfo) => {
        if (statusInfo.status === 'disconnected') {
          console.log('');
          console.log('====================================');
          console.log('✅ 断开连接成功！');
          console.log('  - 状态:', statusInfo.status);
          console.log('  - 消息:', statusInfo.message);
          console.log('====================================');
        }
      });
      
      // 执行断开
      mqttManager.disconnect();
      
      console.log('⏳ 断开命令已发送，等待响应...');
      
      // 1秒后检查状态
      setTimeout(() => {
        console.log('');
        console.log('📊 断开后状态：');
        console.log('  - isConnected:', mqttManager.isConnected);
        console.log('  - isConnecting:', mqttManager.isConnecting);
        console.log('  - client:', mqttManager.client ? '存在' : 'null');
        console.log('');
        
        if (!mqttManager.isConnected && !mqttManager.client) {
          console.log('✅✅✅ 断开连接功能正常！✅✅✅');
        } else {
          console.log('⚠️ 断开可能未完成，请检查日志');
        }
      }, 1000);
      
    } else {
      console.log('⚠️ 当前未连接，无法测试断开功能');
      console.log('');
      console.log('💡 建议操作：');
      console.log('  1. 先点击"连接"按钮连接到MQTT服务器');
      console.log('  2. 等待连接成功');
      console.log('  3. 再次运行此测试脚本');
      console.log('');
      console.log('或者手动测试：');
      console.log('  1. 连接到MQTT服务器');
      console.log('  2. 点击"断开连接"按钮');
      console.log('  3. 观察状态变化和控制台日志');
    }
  }
}

console.log('');
console.log('====================================');
console.log('📝 测试说明：');
console.log('  - 如果已连接，会自动执行断开操作');
console.log('  - 观察控制台输出的状态变化');
console.log('  - 检查页面上的状态指示器');
console.log('====================================');

