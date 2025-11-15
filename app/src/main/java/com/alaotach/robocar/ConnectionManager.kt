package com.alaotach.robocar

import android.Manifest
import android.bluetooth.BluetoothAdapter
import android.bluetooth.BluetoothDevice
import android.bluetooth.BluetoothSocket
import android.content.Context
import android.content.pm.PackageManager
import android.os.Build
import androidx.core.app.ActivityCompat
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.withContext
import okhttp3.OkHttpClient
import okhttp3.Request
import java.io.IOException
import java.io.OutputStream
import java.util.UUID
import java.util.concurrent.TimeUnit

class ConnectionManager(private val context: Context) {
    
    // Bluetooth components
    private val bluetoothAdapter: BluetoothAdapter? = BluetoothAdapter.getDefaultAdapter()
    private var bluetoothSocket: BluetoothSocket? = null
    private var outputStream: OutputStream? = null
    private val SPP_UUID: UUID = UUID.fromString("00001101-0000-1000-8000-00805F9B34FB")
    
    // WiFi components
    private val httpClient = OkHttpClient.Builder()
        .connectTimeout(5, TimeUnit.SECONDS)
        .readTimeout(3, TimeUnit.SECONDS)
        .writeTimeout(3, TimeUnit.SECONDS)
        .build()
    
    private var wifiBaseUrl: String = ""
    
    // Current connection state
    var isConnected: Boolean = false
        private set
    
    var currentMode: ConnectionMode? = null
        private set
    
    //===========================================
    // Bluetooth Functions
    //===========================================
    
    fun isBluetoothAvailable(): Boolean = bluetoothAdapter != null
    
    fun isBluetoothEnabled(): Boolean = bluetoothAdapter?.isEnabled == true
    
    fun hasBluetoothPermissions(): Boolean {
        return if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.S) {
            ActivityCompat.checkSelfPermission(context, Manifest.permission.BLUETOOTH_CONNECT) == PackageManager.PERMISSION_GRANTED &&
            ActivityCompat.checkSelfPermission(context, Manifest.permission.BLUETOOTH_SCAN) == PackageManager.PERMISSION_GRANTED
        } else {
            ActivityCompat.checkSelfPermission(context, Manifest.permission.BLUETOOTH) == PackageManager.PERMISSION_GRANTED &&
            ActivityCompat.checkSelfPermission(context, Manifest.permission.BLUETOOTH_ADMIN) == PackageManager.PERMISSION_GRANTED
        }
    }
    
    fun getPairedDevices(): List<BluetoothDevice> {
        if (!hasBluetoothPermissions()) return emptyList()
        return try {
            bluetoothAdapter?.bondedDevices?.toList() ?: emptyList()
        } catch (e: SecurityException) {
            emptyList()
        }
    }
    
    suspend fun connectBluetooth(device: BluetoothDevice): Result<Unit> = withContext(Dispatchers.IO) {
        try {
            if (!hasBluetoothPermissions()) {
                return@withContext Result.failure(SecurityException("Bluetooth permissions not granted"))
            }
            
            disconnect()
            
            bluetoothSocket = device.createRfcommSocketToServiceRecord(SPP_UUID)
            bluetoothAdapter?.cancelDiscovery()
            bluetoothSocket?.connect()
            outputStream = bluetoothSocket?.outputStream
            
            isConnected = true
            currentMode = ConnectionMode.BLUETOOTH
            Result.success(Unit)
        } catch (e: IOException) {
            disconnect()
            Result.failure(e)
        } catch (e: SecurityException) {
            disconnect()
            Result.failure(e)
        }
    }
    
    //===========================================
    // WiFi Functions
    //===========================================
    
    suspend fun connectWiFi(ipAddress: String, port: Int = 80): Result<Unit> = withContext(Dispatchers.IO) {
        try {
            disconnect()
            
            wifiBaseUrl = "http://$ipAddress:$port"
            
            // Test connection
            val request = Request.Builder()
                .url("$wifiBaseUrl/status")
                .get()
                .build()
            
            val response = httpClient.newCall(request).execute()
            
            if (response.isSuccessful) {
                response.close()
                isConnected = true
                currentMode = ConnectionMode.WIFI
                Result.success(Unit)
            } else {
                response.close()
                Result.failure(IOException("Server returned error: ${response.code}"))
            }
        } catch (e: Exception) {
            disconnect()
            Result.failure(e)
        }
    }
    
    fun isValidIPAddress(ip: String): Boolean {
        val parts = ip.split(".")
        if (parts.size != 4) return false
        return parts.all { part ->
            try {
                val num = part.toInt()
                num in 0..255
            } catch (e: NumberFormatException) {
                false
            }
        }
    }
    
    //===========================================
    // Unified Send Command
    //===========================================
    
    suspend fun sendCommand(command: String): Result<Unit> = withContext(Dispatchers.IO) {
        try {
            if (!isConnected) {
                return@withContext Result.failure(IOException("Not connected"))
            }
            
            when (currentMode) {
                ConnectionMode.BLUETOOTH -> sendBluetoothCommand(command)
                ConnectionMode.WIFI -> sendWiFiCommand(command)
                null -> Result.failure(IOException("No connection mode set"))
            }
        } catch (e: Exception) {
            Result.failure(e)
        }
    }
    
    private suspend fun sendBluetoothCommand(command: String): Result<Unit> = withContext(Dispatchers.IO) {
        try {
            if (outputStream == null) {
                return@withContext Result.failure(IOException("Bluetooth not connected"))
            }
            
            // Send each character in the command
            command.forEach { char ->
                outputStream?.write(char.code)
            }
            outputStream?.flush()
            
            Result.success(Unit)
        } catch (e: IOException) {
            disconnect()
            Result.failure(e)
        }
    }
    
    private suspend fun sendWiFiCommand(command: String): Result<Unit> = withContext(Dispatchers.IO) {
        try {
            if (wifiBaseUrl.isEmpty()) {
                return@withContext Result.failure(IOException("WiFi not connected"))
            }
            
            val request = Request.Builder()
                .url("$wifiBaseUrl/control?cmd=$command")
                .get()
                .build()
            
            val response = httpClient.newCall(request).execute()
            
            if (response.isSuccessful) {
                response.close()
                Result.success(Unit)
            } else {
                response.close()
                Result.failure(IOException("Command failed: ${response.code}"))
            }
        } catch (e: IOException) {
            Result.failure(e)
        }
    }
    
    //===========================================
    // Disconnect
    //===========================================
    
    fun disconnect() {
        try {
            outputStream?.close()
            bluetoothSocket?.close()
        } catch (e: IOException) {
            // Ignore
        } finally {
            outputStream = null
            bluetoothSocket = null
            wifiBaseUrl = ""
            isConnected = false
            currentMode = null
        }
    }
}
