package com.proyectograu.lan

import android.os.Bundle
import android.widget.Button
import android.widget.EditText
import androidx.appcompat.app.AppCompatActivity

class MainActivity : AppCompatActivity() {

    private external fun nativeSetServerIp(ip: String)
    private external fun nativeSetPlayerId(id: Int)
    private external fun nativeConnect()
    private external fun nativeDisconnect()
    private external fun nativeSetLocalState(x: Float, y: Float, z: Float, rotation: Float)

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContentView(R.layout.activity_main)

        val libraryPath = "${applicationInfo.nativeLibraryDir}/libgrau_lan.so"
        NoRootInjector.inject(libraryPath)

        val editIp = findViewById<EditText>(R.id.editIp)
        val btnConnect = findViewById<Button>(R.id.btnConnect)

        btnConnect.setOnClickListener {
            val ip = editIp.text.toString().ifBlank { "192.168.1.50" }
            nativeSetServerIp(ip)
            nativeSetPlayerId(android.os.Process.myPid())
            nativeConnect()
            NoRootInjector.launch(this, GAME_PACKAGE)
        }
    }

    override fun onDestroy() {
        nativeDisconnect()
        super.onDestroy()
    }

    companion object {
        const val GAME_PACKAGE = "com.proyectograu.game"
    }
}
