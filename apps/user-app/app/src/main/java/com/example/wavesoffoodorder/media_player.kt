package com.example.wavesoffoodorder

import android.os.Bundle
import androidx.activity.enableEdgeToEdge
import androidx.appcompat.app.AppCompatActivity
import androidx.core.view.ViewCompat
import androidx.core.view.WindowInsetsCompat
import androidx.media3.common.MediaItem
import androidx.media3.exoplayer.ExoPlayer
import com.example.wavesoffoodorder.databinding.ActivityMediaPlayerBinding

class media_player : AppCompatActivity() {

    lateinit var binding: ActivityMediaPlayerBinding

    lateinit var player:ExoPlayer

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        enableEdgeToEdge()
        binding = ActivityMediaPlayerBinding.inflate(layoutInflater)
        setContentView(binding.root)
        val url = "https://firebasestorage.googleapis.com/v0/b/wave-of-food-order-ca541.appspot.com/o/live_stream%2Ffood.mp4?alt=media&token=cda37de2-4265-487f-8696-ee427625adba"
        player = ExoPlayer.Builder(this).build()
        binding.playerView.player = player

        val mediaItem = MediaItem.fromUri(url!!)
        player.setMediaItem(mediaItem)
        player.prepare()
        player.play()


    }

    override fun onStop() {
        super.onStop()
        player.release()
    }
}