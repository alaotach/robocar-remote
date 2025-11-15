package com.alaotach.robocar

import android.Manifest
import android.bluetooth.BluetoothAdapter
import android.content.Intent
import android.os.Build
import android.os.Bundle
import android.widget.Toast
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.activity.result.contract.ActivityResultContracts
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.LazyColumn
import androidx.compose.foundation.lazy.items
import androidx.compose.foundation.lazy.itemsIndexed
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.text.KeyboardOptions
import androidx.compose.foundation.verticalScroll
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.filled.*
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.input.KeyboardType
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import androidx.lifecycle.lifecycleScope
import com.alaotach.robocar.ui.theme.RoboCarTheme
import kotlinx.coroutines.flow.first
import kotlinx.coroutines.launch

class MainActivity : ComponentActivity() {
    
    private lateinit var connectionManager: ConnectionManager
    private lateinit var preferencesManager: PreferencesManager
    
    // State variables
    private var isConnected by mutableStateOf(false)
    private var currentScreen by mutableStateOf(Screen.MODE_SELECTION)
    private var customButtons by mutableStateOf(ButtonSerializer.getDefaultButtons())
    private var selectedMode by mutableStateOf(ConnectionMode.BLUETOOTH)
    
    // Bluetooth state
    private var pairedDevices by mutableStateOf<List<android.bluetooth.BluetoothDevice>>(emptyList())
    
    // WiFi state
    private var wifiIp by mutableStateOf("192.168.4.1")
    private var wifiPort by mutableStateOf("80")
    private var isConnecting by mutableStateOf(false)
    
    // Permission launchers
    private val enableBluetoothLauncher = registerForActivityResult(
        ActivityResultContracts.StartActivityForResult()
    ) { loadPairedDevices() }
    
    private val requestPermissionsLauncher = registerForActivityResult(
        ActivityResultContracts.RequestMultiplePermissions()
    ) { permissions ->
        if (permissions.values.all { it }) {
            checkBluetoothAndLoadDevices()
        }
    }
    
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        
        connectionManager = ConnectionManager(this)
        preferencesManager = PreferencesManager(this)
        
        // Load saved preferences
        lifecycleScope.launch {
            customButtons = preferencesManager.customButtons.first()
            selectedMode = preferencesManager.connectionMode.first()
            wifiIp = preferencesManager.wifiIp.first()
            wifiPort = preferencesManager.wifiPort.first().toString()
        }
        
        setContent {
            RoboCarTheme {
                Surface(
                    modifier = Modifier.fillMaxSize(),
                    color = MaterialTheme.colorScheme.background
                ) {
                    when (currentScreen) {
                        Screen.MODE_SELECTION -> ModeSelectionScreen()
                        Screen.BLUETOOTH_DEVICE_SELECT -> BluetoothDeviceScreen()
                        Screen.WIFI_CONFIG -> WiFiConfigScreen()
                        Screen.CONTROLLER -> ControllerScreen()
                        Screen.BUTTON_EDITOR -> ButtonEditorScreen()
                    }
                }
            }
        }
        
        // Request Bluetooth permissions if needed
        if (selectedMode == ConnectionMode.BLUETOOTH) {
            requestBluetoothPermissions()
        }
    }
    
    //===========================================
    // Permission Handling
    //===========================================
    
    private fun requestBluetoothPermissions() {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.S) {
            requestPermissionsLauncher.launch(
                arrayOf(
                    Manifest.permission.BLUETOOTH_CONNECT,
                    Manifest.permission.BLUETOOTH_SCAN
                )
            )
        } else {
            checkBluetoothAndLoadDevices()
        }
    }
    
    private fun checkBluetoothAndLoadDevices() {
        if (!connectionManager.isBluetoothAvailable()) {
            showToast("Bluetooth not available")
            return
        }
        if (!connectionManager.isBluetoothEnabled()) {
            val enableBtIntent = Intent(BluetoothAdapter.ACTION_REQUEST_ENABLE)
            enableBluetoothLauncher.launch(enableBtIntent)
        } else {
            loadPairedDevices()
        }
    }
    
    private fun loadPairedDevices() {
        pairedDevices = connectionManager.getPairedDevices()
    }
    
    //===========================================
    // Connection Functions
    //===========================================
    
    private fun connectBluetooth(device: android.bluetooth.BluetoothDevice) {
        isConnecting = true
        lifecycleScope.launch {
            connectionManager.connectBluetooth(device).fold(
                onSuccess = {
                    isConnected = true
                    isConnecting = false
                    currentScreen = Screen.CONTROLLER
                    preferencesManager.saveBluetoothDevice(device.address)
                    showToast("Connected via Bluetooth")
                },
                onFailure = { error ->
                    isConnecting = false
                    showToast("Connection failed: ${error.message}")
                }
            )
        }
    }
    
    private fun connectWiFi() {
        if (!connectionManager.isValidIPAddress(wifiIp)) {
            showToast("Invalid IP address")
            return
        }
        val port = wifiPort.toIntOrNull() ?: 80
        
        isConnecting = true
        lifecycleScope.launch {
            connectionManager.connectWiFi(wifiIp, port).fold(
                onSuccess = {
                    isConnected = true
                    isConnecting = false
                    currentScreen = Screen.CONTROLLER
                    preferencesManager.saveWiFiSettings(wifiIp, port)
                    showToast("Connected via WiFi")
                },
                onFailure = { error ->
                    isConnecting = false
                    showToast("Connection failed: ${error.message}")
                }
            )
        }
    }
    
    private fun disconnect() {
        connectionManager.disconnect()
        isConnected = false
        currentScreen = Screen.MODE_SELECTION
        showToast("Disconnected")
    }
    
    private fun sendCommand(command: String) {
        lifecycleScope.launch {
            connectionManager.sendCommand(command).fold(
                onSuccess = { /* Success */ },
                onFailure = { error ->
                    showToast("Error: ${error.message}")
                }
            )
        }
    }
    
    private fun showToast(message: String) {
        Toast.makeText(this, message, Toast.LENGTH_SHORT).show()
    }
    
    //===========================================
    // UI Screens
    //===========================================
    
    @Composable
    fun ModeSelectionScreen() {
        Column(
            modifier = Modifier
                .fillMaxSize()
                .padding(16.dp),
            horizontalAlignment = Alignment.CenterHorizontally,
            verticalArrangement = Arrangement.Center
        ) {
            Text(
                "RoboCar Controller",
                fontSize = 32.sp,
                fontWeight = FontWeight.Bold,
                modifier = Modifier.padding(bottom = 48.dp)
            )
            
            Text(
                "Select Connection Mode",
                fontSize = 18.sp,
                modifier = Modifier.padding(bottom = 24.dp)
            )
            
            Button(
                onClick = {
                    selectedMode = ConnectionMode.BLUETOOTH
                    lifecycleScope.launch {
                        preferencesManager.saveConnectionMode(ConnectionMode.BLUETOOTH)
                    }
                    requestBluetoothPermissions()
                    currentScreen = Screen.BLUETOOTH_DEVICE_SELECT
                },
                modifier = Modifier
                    .fillMaxWidth()
                    .height(64.dp)
                    .padding(bottom = 16.dp)
            ) {
                Text("📱 Bluetooth", fontSize = 18.sp)
            }
            
            Button(
                onClick = {
                    selectedMode = ConnectionMode.WIFI
                    lifecycleScope.launch {
                        preferencesManager.saveConnectionMode(ConnectionMode.WIFI)
                    }
                    currentScreen = Screen.WIFI_CONFIG
                },
                modifier = Modifier
                    .fillMaxWidth()
                    .height(64.dp)
                    .padding(bottom = 32.dp)
            ) {
                Text("📡 WiFi", fontSize = 18.sp)
            }
            
            OutlinedButton(
                onClick = { currentScreen = Screen.BUTTON_EDITOR },
                modifier = Modifier.fillMaxWidth()
            ) {
                Icon(Icons.Default.Edit, contentDescription = null)
                Spacer(Modifier.width(8.dp))
                Text("Customize Buttons")
            }
        }
    }
    
    @OptIn(ExperimentalMaterial3Api::class)
    @Composable
    fun BluetoothDeviceScreen() {
        Column(
            modifier = Modifier
                .fillMaxSize()
                .padding(16.dp)
        ) {
            IconButton(onClick = { currentScreen = Screen.MODE_SELECTION }) {
                Icon(Icons.Default.ArrowBack, "Back")
            }
            
            Text(
                "Select Bluetooth Device",
                fontSize = 24.sp,
                fontWeight = FontWeight.Bold,
                modifier = Modifier.padding(vertical = 16.dp)
            )
            
            if (pairedDevices.isEmpty()) {
                Text("No paired devices found")
            } else {
                LazyColumn {
                    items(pairedDevices) { device ->
                        Card(
                            onClick = { connectBluetooth(device) },
                            modifier = Modifier
                                .fillMaxWidth()
                                .padding(vertical = 4.dp)
                        ) {
                            Column(Modifier.padding(16.dp)) {
                                Text(device.name ?: "Unknown", fontWeight = FontWeight.Bold)
                                Text(device.address, fontSize = 14.sp)
                            }
                        }
                    }
                }
            }
        }
    }
    
    @Composable
    fun WiFiConfigScreen() {
        Column(
            modifier = Modifier
                .fillMaxSize()
                .padding(16.dp),
            horizontalAlignment = Alignment.CenterHorizontally
        ) {
            Row(
                modifier = Modifier.fillMaxWidth(),
                horizontalArrangement = Arrangement.Start
            ) {
                IconButton(onClick = { currentScreen = Screen.MODE_SELECTION }) {
                    Icon(Icons.Default.ArrowBack, "Back")
                }
            }
            
            Text(
                "WiFi Connection",
                fontSize = 28.sp,
                fontWeight = FontWeight.Bold,
                modifier = Modifier.padding(bottom = 32.dp)
            )
            
            OutlinedTextField(
                value = wifiIp,
                onValueChange = { wifiIp = it },
                label = { Text("IP Address") },
                placeholder = { Text("192.168.4.1") },
                keyboardOptions = KeyboardOptions(keyboardType = KeyboardType.Number),
                modifier = Modifier
                    .fillMaxWidth()
                    .padding(bottom = 16.dp),
                enabled = !isConnecting
            )
            
            OutlinedTextField(
                value = wifiPort,
                onValueChange = { wifiPort = it },
                label = { Text("Port") },
                placeholder = { Text("80") },
                keyboardOptions = KeyboardOptions(keyboardType = KeyboardType.Number),
                modifier = Modifier
                    .fillMaxWidth()
                    .padding(bottom = 32.dp),
                enabled = !isConnecting
            )
            
            Button(
                onClick = { connectWiFi() },
                modifier = Modifier
                    .fillMaxWidth()
                    .height(56.dp),
                enabled = !isConnecting
            ) {
                if (isConnecting) {
                    CircularProgressIndicator(Modifier.size(24.dp))
                    Spacer(Modifier.width(8.dp))
                }
                Text(if (isConnecting) "Connecting..." else "Connect")
            }
        }
    }
    
    @Composable
    fun ControllerScreen() {
        Column(
            modifier = Modifier
                .fillMaxSize()
                .padding(16.dp),
            horizontalAlignment = Alignment.CenterHorizontally
        ) {
            // Header
            Row(
                modifier = Modifier.fillMaxWidth(),
                horizontalArrangement = Arrangement.SpaceBetween,
                verticalAlignment = Alignment.CenterVertically
            ) {
                Column {
                    Text("RoboCar", fontSize = 24.sp, fontWeight = FontWeight.Bold)
                    Text(
                        "Connected via ${selectedMode.name}",
                        fontSize = 14.sp,
                        color = MaterialTheme.colorScheme.primary
                    )
                }
                IconButton(onClick = { currentScreen = Screen.BUTTON_EDITOR }) {
                    Icon(Icons.Default.Settings, "Settings")
                }
            }
            
            Spacer(Modifier.height(24.dp))
            
            // Custom Buttons Grid
            Column(
                modifier = Modifier
                    .weight(1f)
                    .verticalScroll(rememberScrollState()),
                horizontalAlignment = Alignment.CenterHorizontally
            ) {
                customButtons.chunked(2).forEach { rowButtons ->
                    Row(
                        modifier = Modifier
                            .fillMaxWidth()
                            .padding(vertical = 8.dp),
                        horizontalArrangement = Arrangement.spacedBy(8.dp)
                    ) {
                        rowButtons.forEach { button ->
                            CustomControlButton(
                                button = button,
                                onClick = { sendCommand(button.command) },
                                modifier = Modifier.weight(1f)
                            )
                        }
                        // Fill empty space if odd number
                        if (rowButtons.size == 1) {
                            Spacer(Modifier.weight(1f))
                        }
                    }
                }
            }
            
            OutlinedButton(
                onClick = { disconnect() },
                modifier = Modifier
                    .fillMaxWidth()
                    .padding(top = 16.dp)
            ) {
                Text("Disconnect")
            }
        }
    }
    
    @Composable
    fun ButtonEditorScreen() {
        var editButtons by remember { mutableStateOf(customButtons.toMutableList()) }
        var showAddDialog by remember { mutableStateOf(false) }
        
        Column(
            modifier = Modifier
                .fillMaxSize()
                .padding(16.dp)
        ) {
            Row(
                modifier = Modifier.fillMaxWidth(),
                horizontalArrangement = Arrangement.SpaceBetween,
                verticalAlignment = Alignment.CenterVertically
            ) {
                IconButton(onClick = {
                    currentScreen = if (isConnected) Screen.CONTROLLER else Screen.MODE_SELECTION
                }) {
                    Icon(Icons.Default.ArrowBack, "Back")
                }
                
                TextButton(onClick = {
                    customButtons = editButtons
                    lifecycleScope.launch {
                        preferencesManager.saveCustomButtons(editButtons)
                    }
                    showToast("Buttons saved")
                    currentScreen = if (isConnected) Screen.CONTROLLER else Screen.MODE_SELECTION
                }) {
                    Text("Save")
                }
            }
            
            Text(
                "Custom Buttons",
                fontSize = 24.sp,
                fontWeight = FontWeight.Bold,
                modifier = Modifier.padding(vertical = 16.dp)
            )
            
            LazyColumn(
                modifier = Modifier.weight(1f)
            ) {
                itemsIndexed(editButtons) { index, button ->
                    ButtonEditItem(
                        button = button,
                        onDelete = { editButtons.removeAt(index) },
                        onEdit = { newButton -> editButtons[index] = newButton }
                    )
                }
            }
            
            Button(
                onClick = { showAddDialog = true },
                modifier = Modifier
                    .fillMaxWidth()
                    .padding(top = 16.dp)
            ) {
                Icon(Icons.Default.Add, null)
                Spacer(Modifier.width(8.dp))
                Text("Add Button")
            }
            
            Button(
                onClick = {
                    editButtons.clear()
                    editButtons.addAll(ButtonSerializer.getDefaultButtons())
                },
                modifier = Modifier.fillMaxWidth()
            ) {
                Text("Reset to Default")
            }
        }
        
        if (showAddDialog) {
            AddButtonDialog(
                onDismiss = { showAddDialog = false },
                onAdd = { newButton ->
                    editButtons.add(newButton)
                    showAddDialog = false
                }
            )
        }
    }
    
    @OptIn(ExperimentalMaterial3Api::class)
    @Composable
    fun ButtonEditItem(
        button: CustomButton,
        onDelete: () -> Unit,
        onEdit: (CustomButton) -> Unit
    ) {
        var showEditDialog by remember { mutableStateOf(false) }
        
        Card(
            modifier = Modifier
                .fillMaxWidth()
                .padding(vertical = 4.dp)
        ) {
            Row(
                modifier = Modifier
                    .fillMaxWidth()
                    .padding(16.dp),
                horizontalArrangement = Arrangement.SpaceBetween,
                verticalAlignment = Alignment.CenterVertically
            ) {
                Column(modifier = Modifier.weight(1f)) {
                    Text(button.label, fontWeight = FontWeight.Bold)
                    Text("Command: ${button.command}", fontSize = 14.sp)
                }
                IconButton(onClick = { showEditDialog = true }) {
                    Icon(Icons.Default.Edit, "Edit")
                }
                IconButton(onClick = onDelete) {
                    Icon(Icons.Default.Delete, "Delete")
                }
            }
        }
        
        if (showEditDialog) {
            EditButtonDialog(
                button = button,
                onDismiss = { showEditDialog = false },
                onSave = { edited ->
                    onEdit(edited)
                    showEditDialog = false
                }
            )
        }
    }
    
    @Composable
    fun AddButtonDialog(onDismiss: () -> Unit, onAdd: (CustomButton) -> Unit) {
        var label by remember { mutableStateOf("") }
        var command by remember { mutableStateOf("") }
        
        AlertDialog(
            onDismissRequest = onDismiss,
            title = { Text("Add Custom Button") },
            text = {
                Column {
                    OutlinedTextField(
                        value = label,
                        onValueChange = { label = it },
                        label = { Text("Button Label") },
                        modifier = Modifier
                            .fillMaxWidth()
                            .padding(bottom = 8.dp)
                    )
                    OutlinedTextField(
                        value = command,
                        onValueChange = { command = it },
                        label = { Text("Command") },
                        placeholder = { Text("F, B, L, R, etc.") },
                        modifier = Modifier.fillMaxWidth()
                    )
                }
            },
            confirmButton = {
                TextButton(
                    onClick = {
                        if (label.isNotBlank() && command.isNotBlank()) {
                            onAdd(CustomButton(
                                id = System.currentTimeMillis().toString(),
                                label = label,
                                command = command
                            ))
                        }
                    }
                ) {
                    Text("Add")
                }
            },
            dismissButton = {
                TextButton(onClick = onDismiss) {
                    Text("Cancel")
                }
            }
        )
    }
    
    @Composable
    fun EditButtonDialog(
        button: CustomButton,
        onDismiss: () -> Unit,
        onSave: (CustomButton) -> Unit
    ) {
        var label by remember { mutableStateOf(button.label) }
        var command by remember { mutableStateOf(button.command) }
        
        AlertDialog(
            onDismissRequest = onDismiss,
            title = { Text("Edit Button") },
            text = {
                Column {
                    OutlinedTextField(
                        value = label,
                        onValueChange = { label = it },
                        label = { Text("Button Label") },
                        modifier = Modifier
                            .fillMaxWidth()
                            .padding(bottom = 8.dp)
                    )
                    OutlinedTextField(
                        value = command,
                        onValueChange = { command = it },
                        label = { Text("Command") },
                        modifier = Modifier.fillMaxWidth()
                    )
                }
            },
            confirmButton = {
                TextButton(
                    onClick = {
                        if (label.isNotBlank() && command.isNotBlank()) {
                            onSave(button.copy(label = label, command = command))
                        }
                    }
                ) {
                    Text("Save")
                }
            },
            dismissButton = {
                TextButton(onClick = onDismiss) {
                    Text("Cancel")
                }
            }
        )
    }
    
    @Composable
    fun CustomControlButton(
        button: CustomButton,
        onClick: () -> Unit,
        modifier: Modifier = Modifier
    ) {
        val colors = when (button.color) {
            ButtonColor.ERROR -> ButtonDefaults.buttonColors(containerColor = MaterialTheme.colorScheme.error)
            ButtonColor.SUCCESS -> ButtonDefaults.buttonColors(containerColor = MaterialTheme.colorScheme.tertiary)
            ButtonColor.SECONDARY -> ButtonDefaults.buttonColors(containerColor = MaterialTheme.colorScheme.secondary)
            else -> ButtonDefaults.buttonColors()
        }
        
        Button(
            onClick = onClick,
            modifier = modifier.height(80.dp),
            colors = colors
        ) {
            Text(button.label, fontSize = 16.sp, fontWeight = FontWeight.Bold)
        }
    }
    
    override fun onDestroy() {
        super.onDestroy()
        connectionManager.disconnect()
    }
}

enum class Screen {
    MODE_SELECTION,
    BLUETOOTH_DEVICE_SELECT,
    WIFI_CONFIG,
    CONTROLLER,
    BUTTON_EDITOR
}
