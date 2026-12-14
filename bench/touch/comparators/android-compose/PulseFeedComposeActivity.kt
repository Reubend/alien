// bench/touch/comparators/android-compose/PulseFeedComposeActivity.kt
//
// Feature-matched Jetpack Compose comparator for examples/touch/pulse_feed.aln
// and bench/touch/comparators/ios-swiftui/PulseFeedApp.swift: 10,000 lazy
// 40 dp rows with 14 sp text, no extra controls or demo assets.
package com.comparator.pulsefeed.compose

import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.height
import androidx.compose.foundation.lazy.LazyColumn
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp

class PulseFeedComposeActivity : ComponentActivity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContent {
            MaterialTheme {
                PulseFeedComposeScreen()
            }
        }
    }
}

@Composable
fun PulseFeedComposeScreen() {
    LazyColumn(modifier = Modifier.fillMaxSize()) {
        items(count = 10_000, key = { idx -> idx }) { idx ->
            Box(
                modifier = Modifier.fillMaxWidth().height(40.dp),
                contentAlignment = Alignment.CenterStart
            ) {
                Text(text = "Pulse $idx", fontSize = 14.sp)
            }
        }
    }
}
