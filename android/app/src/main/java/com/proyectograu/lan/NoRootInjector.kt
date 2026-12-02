package com.proyectograu.lan

import android.content.Context
import android.content.Intent

/**
 * No-root injection scaffold.
 *
 * Android no permite cargar una .so en el proceso de otra app sin root/ptrace.
 * Sin root, este objeto carga la .so en el proceso propio y lanza Proyecto Grau.
 * Para inyección real cross-process sin root, parchea el APK de Proyecto Grau
 * (agrega `System.loadLibrary("grau_lan")` y la .so, re-firma, reinstala).
 */
object NoRootInjector {

    @JvmStatic
    fun inject(libraryPath: String) {
        System.load(libraryPath)
    }

    @JvmStatic
    fun launch(context: Context, gamePackage: String) {
        val intent = context.packageManager.getLaunchIntentForPackage(gamePackage) ?: return
        intent.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK)
        context.startActivity(intent)
    }
}
