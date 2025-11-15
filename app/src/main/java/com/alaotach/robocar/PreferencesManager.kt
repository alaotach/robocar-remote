package com.alaotach.robocar

import android.content.Context
import androidx.datastore.core.DataStore
import androidx.datastore.preferences.core.Preferences
import androidx.datastore.preferences.core.edit
import androidx.datastore.preferences.core.intPreferencesKey
import androidx.datastore.preferences.core.stringPreferencesKey
import androidx.datastore.preferences.preferencesDataStore
import kotlinx.coroutines.flow.Flow
import kotlinx.coroutines.flow.map

private val Context.dataStore: DataStore<Preferences> by preferencesDataStore(name = "robocar_settings")

class PreferencesManager(private val context: Context) {
    
    companion object {
        private val CONNECTION_MODE = stringPreferencesKey("connection_mode")
        private val BLUETOOTH_DEVICE = stringPreferencesKey("bluetooth_device")
        private val WIFI_IP = stringPreferencesKey("wifi_ip")
        private val WIFI_PORT = intPreferencesKey("wifi_port")
        private val CUSTOM_BUTTONS = stringPreferencesKey("custom_buttons")
    }
    
    // Save connection mode
    suspend fun saveConnectionMode(mode: ConnectionMode) {
        context.dataStore.edit { preferences ->
            preferences[CONNECTION_MODE] = mode.name
        }
    }
    
    // Get connection mode
    val connectionMode: Flow<ConnectionMode> = context.dataStore.data.map { preferences ->
        val modeName = preferences[CONNECTION_MODE] ?: ConnectionMode.BLUETOOTH.name
        try {
            ConnectionMode.valueOf(modeName)
        } catch (e: IllegalArgumentException) {
            ConnectionMode.BLUETOOTH
        }
    }
    
    // Save Bluetooth device
    suspend fun saveBluetoothDevice(address: String) {
        context.dataStore.edit { preferences ->
            preferences[BLUETOOTH_DEVICE] = address
        }
    }
    
    // Get Bluetooth device
    val bluetoothDevice: Flow<String> = context.dataStore.data.map { preferences ->
        preferences[BLUETOOTH_DEVICE] ?: ""
    }
    
    // Save WiFi settings
    suspend fun saveWiFiSettings(ip: String, port: Int) {
        context.dataStore.edit { preferences ->
            preferences[WIFI_IP] = ip
            preferences[WIFI_PORT] = port
        }
    }
    
    // Get WiFi IP
    val wifiIp: Flow<String> = context.dataStore.data.map { preferences ->
        preferences[WIFI_IP] ?: "192.168.4.1"
    }
    
    // Get WiFi Port
    val wifiPort: Flow<Int> = context.dataStore.data.map { preferences ->
        preferences[WIFI_PORT] ?: 80
    }
    
    // Save custom buttons
    suspend fun saveCustomButtons(buttons: List<CustomButton>) {
        context.dataStore.edit { preferences ->
            preferences[CUSTOM_BUTTONS] = ButtonSerializer.toJson(buttons)
        }
    }
    
    // Get custom buttons
    val customButtons: Flow<List<CustomButton>> = context.dataStore.data.map { preferences ->
        val json = preferences[CUSTOM_BUTTONS]
        if (json != null) {
            try {
                ButtonSerializer.fromJson(json)
            } catch (e: Exception) {
                ButtonSerializer.getDefaultButtons()
            }
        } else {
            ButtonSerializer.getDefaultButtons()
        }
    }
}
