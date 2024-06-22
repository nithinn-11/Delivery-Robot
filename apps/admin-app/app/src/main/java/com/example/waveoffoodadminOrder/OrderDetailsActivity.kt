package com.example.waveoffoodadminOrder

import androidx.appcompat.app.AppCompatActivity
import android.os.Bundle
import android.widget.Toast
import androidx.recyclerview.widget.LinearLayoutManager
import com.example.waveoffoodadminOrder.adapter.OrderDetailsAdapter
import com.example.waveoffoodadminOrder.databinding.ActivityOrderDetailsBinding
import com.example.waveoffoodadminOrder.model.OrderDetails
import com.google.firebase.auth.FirebaseAuth
import com.google.firebase.database.*

class OrderDetailsActivity : AppCompatActivity() {
    private val binding: ActivityOrderDetailsBinding by lazy {
        ActivityOrderDetailsBinding.inflate(layoutInflater)
    }

    private var userName: String? = null
    private var address: String? = null
    private var phoneNumber: String? = null
    private var totalPrice: String? = null
    private var foodNames: ArrayList<String> = arrayListOf()
    private var foodImages: ArrayList<String> = arrayListOf()
    private var foodQuantity: ArrayList<Int> = arrayListOf()
    private var foodPrices: ArrayList<String> = arrayListOf()

    private lateinit var database: FirebaseDatabase
    private lateinit var auth: FirebaseAuth

    private var instructionsref: String? = null

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContentView(binding.root)

        auth = FirebaseAuth.getInstance()
        // Initialize Firebase database
        database = FirebaseDatabase.getInstance()

        binding.backeButton.setOnClickListener {
            finish()
        }
        getDataFromIntent()
    }

    private fun getDataFromIntent() {
        val receivedOrderDetails = intent.getSerializableExtra("UserOrderDetails") as OrderDetails
        receivedOrderDetails?.let { orderDetails ->
            userName = orderDetails.userName
            foodNames = orderDetails.foodNames as ArrayList<String>
            foodImages = orderDetails.foodImages as ArrayList<String>
            foodQuantity = orderDetails.foodQuantities as ArrayList<Int>
            address = orderDetails.address
            phoneNumber = orderDetails.phoneNumber
            foodPrices = orderDetails.foodPrices as ArrayList<String>
            totalPrice = orderDetails.totalPrice
            instructionsref = orderDetails.itemPushKey.toString()

            setUserDetail()
            setAdapter()
        }
    }

    private fun setUserDetail() {
        binding.name.text = userName
        binding.address.text = address
        binding.phone.text = phoneNumber
        binding.totalPay.text = totalPrice

        val orderIdReference = database.reference.child("OrderDetails").child(instructionsref!!).child("instructions")

        orderIdReference.addListenerForSingleValueEvent(object : ValueEventListener {
            override fun onDataChange(snapshot: DataSnapshot) {
                val instructions = snapshot.getValue(String::class.java)
                binding.cookingInstructions.text = " Instructions: "+ instructions ?: "No instructions available"
            }

            override fun onCancelled(error: DatabaseError) {
                Toast.makeText(this@OrderDetailsActivity, "Failed to load instructions", Toast.LENGTH_SHORT).show()
            }
        })
    }

    private fun setAdapter() {
        binding.orderDetailRecyclerVew.layoutManager = LinearLayoutManager(this)
        val adapter = OrderDetailsAdapter(this, foodNames, foodImages, foodQuantity, foodPrices)
        binding.orderDetailRecyclerVew.adapter = adapter
    }
}
