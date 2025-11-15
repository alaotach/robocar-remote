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
import java.io.IOException
import java.io.OutputStream
import java.util.UUID

class BluetoothManager(private val context: Context) {
    
    private val bluetoothAdapter: BluetoothAdapter? = BluetoothAdapter.getDefaultAdapter()
    private var bluetoothSocket: BluetoothSocket? = null
    private var outputStream: OutputStream? = null
    
    // Standard UUID for SPP (Serial Port Profile)
    private val SPP_UUID: UUID = UUID.fromString("00001101-0000-1000-8000-00805F9B34FB")
    
    var isConnected: Boolean = false
        private set
    
    /**
     * Check if Bluetooth is available on the device
     */
    fun isBluetoothAvailable(): Boolean {
        return bluetoothAdapter != null
    }
    
    /**
     * Check if Bluetooth is enabled
     */
    fun isBluetoothEnabled(): Boolean {
        return bluetoothAdapter?.isEnabled == true
    }
    
    /**
     * Check if Bluetooth permissions are granted
     */
    fun hasBluetoothPermissions(): Boolean {
        return if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.S) {
            ActivityCompat.checkSelfPermission(
                context,
                Manifest.permission.BLUETOOTH_CONNECT
            ) == PackageManager.PERMISSION_GRANTED &&
            ActivityCompat.checkSelfPermission(
                context,
                Manifest.permission.BLUETOOTH_SCAN
            ) == PackageManager.PERMISSION_GRANTED
        } else {
            ActivityCompat.checkSelfPermission(
                context,
                Manifest.permission.BLUETOOTH
            ) == PackageManager.PERMISSION_GRANTED &&
            ActivityCompat.checkSelfPermission(
                context,
                Manifest.permission.BLUETOOTH_ADMIN
            ) == PackageManager.PERMISSION_GRANTED
        }
    }
    
    /**
     * Get list of paired Bluetooth devices
     */
    fun getPairedDevices(): List<BluetoothDevice> {
        if (!hasBluetoothPermissions()) {
            return emptyList()
        }
        
        return try {
            bluetoothAdapter?.bondedDevices?.toList() ?: emptyList()
        } catch (e: SecurityException) {
            emptyList()
        }
    }
    
    /**
     * Connect to a Bluetooth device
     */
    suspend fun connect(device: BluetoothDevice): Result<Unit> = withContext(Dispatchers.IO) {
        try {
            if (!hasBluetoothPermissions()) {
                return@withContext Result.failure(SecurityException("Bluetooth permissions not granted"))
            }
            
            // Close existing connection if any
            disconnect()
            
            // Create socket
            bluetoothSocket = device.createRfcommSocketToServiceRecord(SPP_UUID)
            
            // Cancel discovery to improve connection speed
            bluetoothAdapter?.cancelDiscovery()
            
            // Connect to the device
            bluetoothSocket?.connect()
            
            // Get output stream
            outputStream = bluetoothSocket?.outputStream
            
            isConnected = true
            Result.success(Unit)
            
        } catch (e: IOException) {
            disconnect()
            Result.failure(e)
        } catch (e: SecurityException) {
            disconnect()
            Result.failure(e)
        }
    }
    
    /**
     * Disconnect from the Bluetooth device
     */
    fun disconnect() {
        try {
            outputStream?.close()
            bluetoothSocket?.close()
        } catch (e: IOException) {
            // Ignore
        } finally {
            outputStream = null
            bluetoothSocket = null
            isConnected = false
        }
    }
    
    /**
     * Send a command to the connected device
     */
    suspend fun sendCommand(command: Char): Result<Unit> = withContext(Dispatchers.IO) {
        try {
            if (!isConnected || outputStream == null) {
                return@withContext Result.failure(IOException("Not connected to device"))
            }
            
            outputStream?.write(command.code)
            outputStream?.flush()
            
            Result.success(Unit)
        } catch (e: IOException) {
            disconnect()
            Result.failure(e)
        }
    }
}
