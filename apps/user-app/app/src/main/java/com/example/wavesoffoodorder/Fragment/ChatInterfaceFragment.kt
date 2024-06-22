package com.example.wavesoffoodorder.Fragment

import android.os.Bundle
import android.text.method.ScrollingMovementMethod
import android.view.LayoutInflater
import android.view.View
import android.view.ViewGroup
import android.widget.Button
import android.widget.EditText
import android.widget.TextView
import android.widget.Toast
import androidx.fragment.app.Fragment
import androidx.lifecycle.repeatOnLifecycle
import com.example.wavesoffoodorder.BuildConfig
import com.example.wavesoffoodorder.R
import com.google.ai.client.generativeai.GenerativeModel
import kotlinx.coroutines.MainScope
import kotlinx.coroutines.launch



class ChatInterfaceFragment : Fragment() {
    private lateinit var userInputEditText: EditText
    private lateinit var sendButton: Button
    private lateinit var chatHistoryTextView: TextView


    override fun onCreateView(
        inflater: LayoutInflater, container: ViewGroup?,
        savedInstanceState: Bundle?
    ): View? {
        // Inflate the layout for this fragment
        val view = inflater.inflate(R.layout.fragment_chat, container, false)
        // Initialize views
        userInputEditText = view.findViewById(R.id.userInputEditText)
        sendButton = view.findViewById(R.id.sendButton)
        chatHistoryTextView = view.findViewById(R.id.chatHistoryTextView)
        var greeting = "Assume that you are an waiter at a Indian restaurant and Welcome a customer in a very polite manner within 50 words"
        generateResponse(greeting,"")
        // Set click listener for send button
        sendButton.setOnClickListener {
            chatHistoryTextView.text = ""
            sendMessage()
        }
        return view
    }
    private fun sendMessage() {
        var message = userInputEditText.text.toString().trim()
        if (message.isNotEmpty()) {
            // Display user message in chat history
            appendMessage("You: $message")
            // Process user message (e.g., send to chatbot, handle locally, etc.)
            var waiter = "Assume that you are an waiter at a five star restaurant and respond to only health,food related prompts in a polite way.If the question is not related to restaurant apologise in a very polite way.\n"
            generateResponse(message,waiter)
            chatHistoryTextView.movementMethod = ScrollingMovementMethod()
            userInputEditText.text.clear()
        }
    }

    private fun appendMessage(message: String) {
        // Append message to chat history TextView
        val currentText = chatHistoryTextView.text.toString()
        val newText = if (currentText.isEmpty()) message else "$currentText\n$message"
        chatHistoryTextView.text = newText
    }
    // Sample method to generate a response for the user message
    private fun generateResponse( message: String, waiter: String): String {
        var reply = ""
        // You can implement your chatbot logic here
        val generativeModel = GenerativeModel(
            // For text-only input, use the gemini-pro model
            modelName = "gemini-pro",
            // API key is injected at build time from local.properties (see apps/user-app/README.md).
            // Never hard-code the key in source control.
            apiKey = BuildConfig.GEMINI_API_KEY
        )
        // Use MainScope to launch the coroutine for asynchronous API call
        MainScope().launch {
            // Call the API to generate content
            var lock = false
            val Keywords = arrayOf(
                "food","meal","dish","cuisine","recipe","menu","eat","ingredient","gym","nutrition","calories","diet","cooking","health","breakfast","lunch","dinner","order",
                "healthy","nutrition","wellness","fitness","diet","exercise","medical","doctor","hospital","well-being")

            for (keyword in Keywords) {
                if (message.contains(keyword, ignoreCase = true)) {
                    lock = true
                }
            }

            var response = generativeModel.generateContent( waiter+ "and this the input message\n" + message )

            if (lock && waiter.isNotEmpty() ) {

                Toast.makeText(context, "loading", Toast.LENGTH_SHORT).show()
                response = generativeModel.generateContent(  waiter+ "suggest food and take this the input message\n" + message )
                var food_items = response.text.toString()
                food_items = food_items + "among all these food items take a single food item to consume in restaurant and give discription in two lines"
                var food_item = generativeModel.generateContent(food_items).text.toString()

                var sugar_level = "For this" + food_item + message + "what is the sugar calories to take"
                var sugar_balance = generativeModel.generateContent(sugar_level).text.toString()

                var avoid_ingrediants  = food_item + "what are the Ingrediants to avoid if " + message
                var avoidfood_ingrediants = generativeModel.generateContent(avoid_ingrediants).text.toString()

                var Nutrition = food_item + "give me Nutritional values of the food"
                var nutrionfood_item = generativeModel.generateContent(Nutrition).text.toString()

                reply = "Here is the information " + food_item + sugar_balance + avoidfood_ingrediants + nutrionfood_item

                reply =  reply + " For the given information of this food item give me 30 words discrciption in paragraphs and skip those sections if the information is not provided " +
                        "1. Main Ingrediants 2. Nutritional Inormation 3. health tips "
                reply += "4.sugar percentage + 5.avoidfood ingrediants "
                response = generativeModel.generateContent(reply)

            }

            appendMessage("Chatbot: ${response.text}")
        }
        return ""
    }
}