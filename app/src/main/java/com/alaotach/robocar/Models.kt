package com.alaotach.robocar

import com.google.gson.Gson
import com.google.gson.reflect.TypeToken

// Data class for custom buttons
data class CustomButton(
    val id: String,
    val label: String,
    val command: String,
    val color: ButtonColor = ButtonColor.PRIMARY
)

enum class ButtonColor {
    PRIMARY,
    SECONDARY,
    ERROR,
    SUCCESS
}

// Connection mode
enum class ConnectionMode {
    BLUETOOTH,
    WIFI
}

// Connection settings
data class ConnectionSettings(
    val mode: ConnectionMode = ConnectionMode.BLUETOOTH,
    val bluetoothDeviceAddress: String = "",
    val wifiIpAddress: String = "192.168.4.1",
    val wifiPort: Int = 80
)

// Helper to convert custom buttons to/from JSON
object ButtonSerializer {
    private val gson = Gson()
    
    fun toJson(buttons: List<CustomButton>): String {
        return gson.toJson(buttons)
    }
    
    fun fromJson(json: String): List<CustomButton> {
        val type = object : TypeToken<List<CustomButton>>() {}.type
        return gson.fromJson(json, type)
    }
    
    // Default buttons
    fun getDefaultButtons(): List<CustomButton> {
        return listOf(
            CustomButton("forward", "FORWARD", "F", ButtonColor.PRIMARY),
            CustomButton("backward", "BACKWARD", "B", ButtonColor.PRIMARY),
            CustomButton("left", "LEFT", "L", ButtonColor.PRIMARY),
            CustomButton("right", "RIGHT", "R", ButtonColor.PRIMARY),
            CustomButton("stop", "STOP", "S", ButtonColor.ERROR)
        )
    }
}
